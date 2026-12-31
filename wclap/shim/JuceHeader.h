// In place of the Projucer's header, which includes modules a page doesn't have
#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_extra/juce_gui_extra.h>

#include <atomic>
#include <deque>
#include <mutex>

#if SHOWMIDI_EDITOR
 #include "BinaryData.h"
#endif

using namespace juce;

namespace ProjectInfo
{
    const char* const  projectName    = "ShowMIDI";
    const char* const  companyName    = "Uwyn";
    const char* const  versionString  = JucePlugin_VersionString;
}

// The host connects the MIDI, the original opens devices only as an application. In place of juce_audio_devices:
struct MidiDeviceInfo
{
    String name, identifier;

    bool operator== (const MidiDeviceInfo& other) const { return identifier == other.identifier; }
    bool operator!= (const MidiDeviceInfo& other) const { return ! operator== (other); }
};

struct MidiInput;

struct MidiInputCallback
{
    virtual ~MidiInputCallback() = default;
    virtual void handleIncomingMidiMessage (MidiInput*, const MidiMessage&) = 0;
};

struct MidiInput
{
    static Array<MidiDeviceInfo> getAvailableDevices() { return {}; }
    static std::unique_ptr<MidiInput> openDevice (const String&, MidiInputCallback*) { return nullptr; }
    void start() {}
};
