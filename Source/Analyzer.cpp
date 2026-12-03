#include "Analyzer.h"
#include <cmath>
#include <algorithm>
#include <array>

using namespace juce;

namespace
{
const char* kNames[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
// หมายเลข Camelot ของตัวโน้ต tonic แต่ละตัว (index = pitch class, 0 = C)
const int kCamMaj[12] = { 8, 3, 10, 5, 12, 7, 2, 9, 4, 11, 6, 1 };   // ต่อท้าย B
const int kCamMin[12] = { 5, 12, 7, 2, 9, 4, 11, 6, 1, 8, 3, 10 };   // ต่อท้าย A

// Key profiles ของ Temperley (ทดสอบแล้วสับสน major/relative minor น้อยกว่า Krumhansl-Kessler)
const double kMajor[12] = { 5.0, 2.0, 3.5, 2.0, 4.5, 4.0, 2.0, 4.5, 2.0, 3.5, 1.5, 4.0 };
const double kMinor[12] = { 5.0, 2.0, 3.5, 4.5, 2.0, 4.0, 2.0, 4.5, 3.5, 2.0, 1.5, 4.0 };

std::vector<float> hann (int n)
{
    std::vector<float> w ((size_t) n);
    for (int i = 0; i < n; ++i)
        w[(size_t) i] = 0.5f - 0.5f * std::cos (MathConstants<float>::twoPi * (float) i / (float) n);
    return w;
}

double pearson (const double* a, const double* b, int n)
{
    double ma = 0, mb = 0;
    for (int i = 0; i < n; ++i) { ma += a[i]; mb += b[i]; }
    ma /= n; mb /= n;
    double sab = 0, saa = 0, sbb = 0;
    for (int i = 0; i < n; ++i)
    {
        const double x = a[i] - ma, y = b[i] - mb;
        sab += x * y; saa += x * x; sbb += y * y;
    }
    return (saa > 0 && sbb > 0) ? sab / std::sqrt (saa * sbb) : 0.0;
}

// ประมาณตำแหน่งยอดจาก 3 จุดรอบ i ให้ได้ค่าทศนิยม
double parabolicPeak (const std::vector<double>& v, int i)
{
    if (i <= 0 || i >= (int) v.size() - 1) return (double) i;
    const double a = v[(size_t) i - 1], b = v[(size_t) i], c = v[(size_t) i + 1];
    const double d = a - 2 * b + c;
    return std::abs (d) < 1e-12 ? (double) i : i + 0.5 * (a - c) / d;
}

bool detectBpm (const std::vector<float>& mono, double sr, double& bpmOut)
{
    constexpr int N = 1024, hop = 512;
    dsp::FFT fft (10);
    const auto win = hann (N);
    std::vector<float> buf (2 * N), prev (N / 2 + 1, 0.0f);
    std::vector<std::array<double, 3>> bands;   // flux 3 ย่าน: เบส/กลาง/สูง
    const int edges[4] = { 1, 6, 41, N / 2 + 1 };

    for (size_t pos = 0; pos + N <= mono.size(); pos += hop)
    {
        for (int i = 0; i < N; ++i) buf[(size_t) i] = mono[pos + (size_t) i] * win[(size_t) i];
        std::fill (buf.begin() + N, buf.end(), 0.0f);
        fft.performFrequencyOnlyForwardTransform (buf.data());

        std::array<double, 3> f { 0.0, 0.0, 0.0 };
        for (int b = 0; b < 3; ++b)
            for (int k = edges[b]; k < edges[b + 1]; ++k)
            {
                const float m = std::log1p (10.0f * buf[(size_t) k]);
                f[(size_t) b] += std::max (0.0f, m - prev[(size_t) k]);
                prev[(size_t) k] = m;
            }
        bands.push_back (f);
    }

    // ปรับระดับแต่ละย่านให้เท่ากันก่อนรวม ไม่งั้นเสียงแฮต/สแนร์จะกลบเสียง kick
    std::vector<double> onset (bands.size(), 0.0);
    for (int b = 0; b < 3; ++b)
    {
        double mean = 0;
        for (auto& f : bands) mean += f[(size_t) b];
        mean = std::max (mean / (double) std::max<size_t> (1, bands.size()), 1e-9);
        for (size_t i = 0; i < bands.size(); ++i) onset[i] += bands[i][(size_t) b] / mean;
    }

    const double fr = sr / hop;                       // เฟรมต่อวินาที
    const int lagMin = (int) std::floor (60.0 * fr / 200.0);
    const int lagMax = (int) std::ceil  (60.0 * fr / 60.0);
    const int n = (int) onset.size();
    if (n < 4 * lagMax + 64 || lagMin < 2) return false;

    // ลบค่าเฉลี่ยเคลื่อนที่ (~0.5 วิ) ให้เหลือแต่จังหวะกระแทก
    {
        std::vector<double> cs ((size_t) n + 1, 0.0);
        for (int i = 0; i < n; ++i) cs[(size_t) i + 1] = cs[(size_t) i] + onset[(size_t) i];
        std::vector<double> out ((size_t) n);
        const int h = (int) (fr * 0.25);
        for (int i = 0; i < n; ++i)
        {
            const int a = std::max (0, i - h), b = std::min (n, i + h + 1);
            const double mean = (cs[(size_t) b] - cs[(size_t) a]) / (b - a);
            out[(size_t) i] = std::max (0.0, onset[(size_t) i] - mean);
        }
        onset.swap (out);
    }

    const int acfSize = 4 * lagMax + 8;
    std::vector<double> acf ((size_t) acfSize, 0.0);
    for (int l = 0; l < acfSize; ++l)
    {
        double s = 0;
        for (int i = 0; i + l < n; ++i) s += onset[(size_t) i] * onset[(size_t) (i + l)];
        acf[(size_t) l] = s / (n - l);
    }

    int bestLag = lagMin;
    double best = -1;
    for (int l = lagMin; l <= lagMax; ++l)
    {
        const double bpm = 60.0 * fr / l;
        const double prior = std::exp (-0.5 * std::pow (std::log2 (bpm / 125.0) / 0.6, 2.0));
        const double score = (acf[(size_t) l] + 0.5 * acf[(size_t) (2 * l)] + 0.25 * acf[(size_t) (4 * l)]) * prior;
        if (score > best) { best = score; bestLag = l; }
    }

    // ปรับละเอียดโดยดูยอดที่ 4 จังหวะ แล้วหารกลับ แม่นกว่าดูจังหวะเดียว
    double period = bestLag;
    {
        const int c = 4 * bestLag;
        int pk = c;
        for (int l = c - 3; l <= c + 3; ++l)
            if (acf[(size_t) l] > acf[(size_t) pk]) pk = l;
        if (pk > c - 3 && pk < c + 3)
            period = parabolicPeak (acf, pk) / 4.0;
    }

    double bpm = 60.0 * fr / period;
    if (std::abs (bpm - std::round (bpm)) < 0.12) bpm = std::round (bpm);
    else bpm = std::round (bpm * 10.0) / 10.0;
    bpmOut = bpm;
    return true;
}

bool detectKey (const std::vector<float>& mono, double sr, int& pcOut, bool& minorOut, double& scoreOut)
{
    constexpr int N = 8192, hop = 4096;
    dsp::FFT fft (13);
    const auto win = hann (N);
    std::vector<float> buf (2 * N);
    double chroma[12] = {};
    int frames = 0;

    // ตาราง bin -> pitch class
    std::vector<int> pcOfBin ((size_t) N / 2 + 1, -1);
    for (int k = 1; k <= N / 2; ++k)
    {
        const double f = k * sr / N;
        if (f < 110.0 || f > 4000.0) continue;
        const int midi = (int) std::lround (69.0 + 12.0 * std::log2 (f / 440.0));
        pcOfBin[(size_t) k] = ((midi % 12) + 12) % 12;
    }

    for (size_t pos = 0; pos + N <= mono.size(); pos += hop)
    {
        for (int i = 0; i < N; ++i) buf[(size_t) i] = mono[pos + (size_t) i] * win[(size_t) i];
        std::fill (buf.begin() + N, buf.end(), 0.0f);
        fft.performFrequencyOnlyForwardTransform (buf.data());

        double c[12] = {}, sum = 0;
        for (int k = 1; k <= N / 2; ++k)
        {
            const int pc = pcOfBin[(size_t) k];
            if (pc < 0) continue;
            const double w = std::sqrt ((double) buf[(size_t) k]);
            c[pc] += w; sum += w;
        }
        if (sum <= 1e-9) continue;
        for (int i = 0; i < 12; ++i) chroma[i] += c[i] / sum;
        ++frames;
    }
    if (frames < 4) return false;

    double best = -2;
    for (int tonic = 0; tonic < 12; ++tonic)
        for (int m = 0; m < 2; ++m)
        {
            double prof[12];
            for (int i = 0; i < 12; ++i)
                prof[i] = (m ? kMinor : kMajor)[(i - tonic + 12) % 12];
            const double r = pearson (chroma, prof, 12);
            if (r > best) { best = r; pcOut = tonic; minorOut = (m == 1); }
        }
    scoreOut = std::max (0.0, best);
    return true;
}
} // namespace

AnalysisResult Analyzer::analyse (const File& file)
{
    AnalysisResult r;

    AudioFormatManager fm;
    fm.registerBasicFormats();
    std::unique_ptr<AudioFormatReader> reader (fm.createReaderFor (file));

    if (reader == nullptr || reader->lengthInSamples < 44100)
    {
        r.error = String::fromUTF8 ("อ่านไฟล์เสียงไม่ได้ (รองรับ mp3, wav, flac, ogg, aiff) หรือไฟล์สั้นเกินไป");
        return r;
    }

    const double sr = reader->sampleRate;
    r.durationSec = (double) reader->lengthInSamples / sr;

    // วิเคราะห์ช่วงกลางเพลงยาวสูงสุด 100 วินาที (เร็ว และตัดอินโทร/เอาท์โทรออก)
    const int64 total = reader->lengthInSamples;
    const int64 maxLen = (int64) (100.0 * sr);
    const int64 num = std::min (total, maxLen);
    const int64 start = (total - num) / 2;

    const int ch = (int) std::max<unsigned int> (1u, reader->numChannels);
    AudioBuffer<float> audio (ch, (int) num);
    reader->read (&audio, 0, (int) num, start, true, ch > 1);

    std::vector<float> mono ((size_t) num, 0.0f);
    for (int c = 0; c < ch; ++c)
    {
        const float* p = audio.getReadPointer (c);
        for (int i = 0; i < (int) num; ++i) mono[(size_t) i] += p[i] / (float) ch;
    }

    double bpm = 0;
    if (! detectBpm (mono, sr, bpm))
    {
        r.error = String::fromUTF8 ("หา BPM ไม่ได้ (เสียงสั้นหรือเงียบเกินไป)");
        return r;
    }
    r.bpm = bpm;

    if (! detectKey (mono, sr, r.keyPc, r.minor, r.keyScore))
    {
        r.error = String::fromUTF8 ("หาคีย์ไม่ได้");
        return r;
    }

    r.keyName = String (kNames[r.keyPc]) + (r.minor ? " minor" : " major");
    r.camelot = String (r.minor ? kCamMin[r.keyPc] : kCamMaj[r.keyPc]) + (r.minor ? "A" : "B");
    r.ok = true;
    return r;
}
