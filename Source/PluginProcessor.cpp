#include "PluginProcessor.h"
#include "PluginEditor.h"

KeyBpmProcessor::KeyBpmProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

bool KeyBpmProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && l.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
}

// ปลั๊กอินนี้เป็นเครื่องมือ ไม่แตะสัญญาณเสียง (ส่งผ่านตรง ๆ)
void KeyBpmProcessor::processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
}

juce::AudioProcessorEditor* KeyBpmProcessor::createEditor() { return new KeyBpmEditor (*this); }

void KeyBpmProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    juce::XmlElement xml ("KeyBpmState");
    xml.setAttribute ("url", lastUrl);
    xml.setAttribute ("file", lastFile);
    xml.setAttribute ("bpm", bpm);
    xml.setAttribute ("key", keyName);
    xml.setAttribute ("camelot", camelot);
    xml.setAttribute ("score", keyScore);
    copyXmlToBinary (xml, dest);
}

void KeyBpmProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName ("KeyBpmState"))
        {
            lastUrl   = xml->getStringAttribute ("url");
            lastFile  = xml->getStringAttribute ("file");
            bpm       = xml->getDoubleAttribute ("bpm");
            keyName   = xml->getStringAttribute ("key");
            camelot   = xml->getStringAttribute ("camelot");
            keyScore  = xml->getDoubleAttribute ("score");
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new KeyBpmProcessor(); }
