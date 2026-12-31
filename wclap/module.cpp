/*
    ShowMIDI as module.wasm: the original's processor, wrapped by the kit's plugin.cpp. SHOWMIDI_HEADLESS leaves out the editor, which
    is ui.wasm (editor.cpp) and gets the MIDI from here.
*/

#include "PluginProcessor.h"
#include "sync.h"

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

namespace
{
using namespace showmidi_sync;

/** Lets the MIDI pass, as the original does, and keeps a copy for the page. */
struct Processor final : showmidi::ShowMIDIPluginAudioProcessor
{
    void prepareToPlay (double sampleRate, int) override { secondsPerSample = 1.0 / sampleRate; }

    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override
    {
        for (const auto event : midi)
        {
            Event message {};

            if (event.numBytes > (int) sizeof (message.data))
                continue; // system exclusive, which the kit doesn't pass on

            message.seconds = seconds + event.samplePosition * secondsPerSample;
            std::copy_n (event.data, event.numBytes, message.data);
            message.size = (std::uint8_t) event.numBytes;
            queue.push (message);
        }

        seconds += buffer.getNumSamples() * secondsPerSample;
    }

    Queue queue;

private:
    double seconds = 0.0, secondsPerSample = 0.0;
};

/** Runs on the main thread, while the audio thread may be processing. */
struct Page final : wclap_juce::PageExtension
{
    void opened() override { justOpened = true; }

    void update (juce::AudioProcessor& processor, const Sender& send) override
    {
        auto& queue = static_cast<Processor&> (processor).queue;

        if (std::exchange (justOpened, false))
            return queue.discardAll(); // what came while no editor was open, the original doesn't show it either

        queue.takeAll (messages);

        if (! messages.empty())
            send (kMidi, messages.data(), messages.size() * sizeof (Event));
    }

private:
    std::vector<Event> messages;
    bool justOpened = false;
};
} // namespace

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Processor(); }

std::unique_ptr<wclap_juce::PageExtension> wclap_juce::createPageExtension() { return std::make_unique<Page>(); }

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_NOTE_EFFECT, CLAP_PLUGIN_FEATURE_UTILITY, nullptr }; // the original's

    static const PluginInfo info {
        "com.uwyn.showmidi.clap", // the original's
        "ShowMIDI",
        "Uwyn",
        "https://github.com/gbevin/ShowMIDI",
        JucePlugin_VersionString,
        "Shows MIDI activity, and nothing where there is none",
        features,
        "/ui/index.html",
        300,
        600
    };

    return info;
}
