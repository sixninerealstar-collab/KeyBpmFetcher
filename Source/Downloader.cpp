#include "Downloader.h"

using namespace juce;

namespace
{
String q (const String& s) { return "\"" + s + "\""; }   // ใส่ " เอง เพราะ String::quoted() จะ escape \ ให้

bool isDirectAudioUrl (const URL& u)
{
    const auto ext = File (u.getFileName()).getFileExtension().toLowerCase();
    return ext == ".mp3" || ext == ".wav" || ext == ".flac" || ext == ".ogg"
        || ext == ".m4a" || ext == ".aiff" || ext == ".aif";
}
} // namespace

File Downloader::outputDir()
{
    auto d = File::getSpecialLocation (File::userMusicDirectory).getChildFile ("KeyBpmFetcher");
    d.createDirectory();
    return d;
}

File Downloader::toolsDir()
{
    return File::getSpecialLocation (File::globalApplicationsDirectory)
               .getChildFile ("KeyBpmFetcher").getChildFile ("tools");
}

DownloadResult Downloader::fetch (const String& rawUrl, const StatusFn& status)
{
    DownloadResult res;
    const String url = rawUrl.trim();

    if (! (url.startsWithIgnoreCase ("http://") || url.startsWithIgnoreCase ("https://"))
        || url.containsAnyOf (" \t\r\n\"<>|^"))
    {
        res.error = String::fromUTF8 ("ลิงก์ไม่ถูกต้อง (ต้องขึ้นต้นด้วย http:// หรือ https://)");
        return res;
    }

    const URL u (url);

    // ---------- 1) ลิงก์ไฟล์เสียงตรง ----------
    if (isDirectAudioUrl (u))
    {
        status (String::fromUTF8 ("กำลังดาวน์โหลดไฟล์เสียง..."));
        auto in = u.createInputStream (URL::InputStreamOptions (URL::ParameterHandling::inAddress)
                                           .withConnectionTimeoutMs (15000)
                                           .withNumRedirectsToFollow (5));
        if (in == nullptr)
        {
            res.error = String::fromUTF8 ("เชื่อมต่อลิงก์ไม่ได้");
            return res;
        }

        auto name = File::createLegalFileName (u.getFileName());
        if (name.isEmpty()) name = "audio.mp3";
        auto dest = outputDir().getChildFile (name).getNonexistentSibling();

        {
            FileOutputStream out (dest);
            if (out.failedToOpen())
            {
                res.error = String::fromUTF8 ("เขียนไฟล์ไม่ได้: ") + dest.getFullPathName();
                return res;
            }
            HeapBlock<char> buf (65536);
            int64 got = 0;
            uint32 lastUpdate = 0;
            for (;;)
            {
                const int n = in->read (buf, 65536);
                if (n <= 0) break;
                out.write (buf, (size_t) n);
                got += n;
                const auto now = Time::getMillisecondCounter();
                if (now - lastUpdate > 250)   // จำกัดการอัปเดต UI ไม่ให้ถี่เกิน
                {
                    lastUpdate = now;
                    status (String::fromUTF8 ("กำลังดาวน์โหลด... ") + String ((double) got / 1048576.0, 1) + " MB");
                }
            }
            out.flush();
        }

        if (dest.getSize() < 1024)
        {
            dest.deleteFile();
            res.error = String::fromUTF8 ("ได้ไฟล์ว่าง ลิงก์อาจต้องล็อกอิน หรือไม่ใช่ไฟล์เสียงจริง");
            return res;
        }
        res.ok = true;
        res.file = dest;
        return res;
    }

    // ---------- 2) ลิงก์หน้าเว็บ -> ใช้ yt-dlp ----------
    status (String::fromUTF8 ("กำลังดึงเสียงจากลิงก์ (yt-dlp)..."));

    const auto tools = toolsDir();
    auto ytdlp = tools.getChildFile ("yt-dlp.exe");
    const String ytCmd = ytdlp.existsAsFile() ? q (ytdlp.getFullPathName()) : String ("yt-dlp");

    String cmd = ytCmd
               + " --no-playlist -x --audio-format mp3 --audio-quality 0"
                 " --restrict-filenames --no-warnings --no-simulate"
                 " --print after_move:filepath";

    auto ffmpeg = tools.getChildFile ("ffmpeg.exe");
    if (ffmpeg.existsAsFile())
        cmd += " --ffmpeg-location " + q (ffmpeg.getFullPathName());

    const auto outTemplate = outputDir().getFullPathName() + File::getSeparatorString() + "%(title).120s.%(ext)s";
    cmd += " -o " + q (outTemplate) + " -- " + q (url);

    ChildProcess child;
    if (! child.start (cmd, ChildProcess::wantStdOut | ChildProcess::wantStdErr))
    {
        res.error = String::fromUTF8 ("เปิด yt-dlp ไม่ได้ กรุณาติดตั้งผ่านตัวติดตั้ง หรือวาง yt-dlp.exe ไว้ที่ ")
                    + tools.getFullPathName();
        return res;
    }

    String output;
    char buf[2048];
    for (;;)
    {
        const int n = child.readProcessOutput (buf, (int) sizeof (buf));
        if (n <= 0) break;
        output += String::fromUTF8 (buf, n);
    }
    child.waitForProcessToFinish (60 * 1000);

    auto lines = StringArray::fromLines (output);
    for (int i = lines.size(); --i >= 0;)
    {
        const File f (lines[i].trim());
        if (lines[i].trim().isNotEmpty() && f.existsAsFile())
        {
            res.ok = true;
            res.file = f;
            return res;
        }
    }

    if (output.trim().isEmpty())
        res.error = String::fromUTF8 ("ไม่พบ yt-dlp/ffmpeg กรุณาติดตั้งผ่านตัวติดตั้งของปลั๊กอิน หรือวางไฟล์ไว้ที่ ")
                    + tools.getFullPathName();
    else
        res.error = String::fromUTF8 ("ดึงเสียงไม่สำเร็จ: ") + output.trim().getLastCharacters (300);
    return res;
}
