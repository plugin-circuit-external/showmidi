/*
    What the module tells the editor: the MIDI the host sent. The original's processor hands every message to its open editor on
    the audio thread. Here the editor is in the page, so the messages wait in a queue until the main thread sends them.
*/

#pragma once

#include <wclap_juce/protocol.h>

#include <array>
#include <atomic>
#include <cstdint>
#include <vector>

namespace showmidi_sync
{
constexpr std::uint8_t kMidi = juce::webclap::protocol::firstPluginType; // to the page: any number of Event

struct Event
{
    double seconds; // of the processed audio, from the start
    std::uint8_t data[7];
    std::uint8_t size;
};

static_assert (sizeof (Event) == 16);

/** One thread writes and one reads. Neither waits or allocates. */
class Queue
{
public:
    /** Drops the message if nobody has read for a while, as with a closed editor. */
    void push (const Event& message) noexcept
    {
        const auto end = written.load (std::memory_order_relaxed);

        if (end - read.load (std::memory_order_acquire) == messages.size())
            return;

        messages[end % messages.size()] = message;
        written.store (end + 1, std::memory_order_release);
    }

    void takeAll (std::vector<Event>& into)
    {
        into.clear();
        const auto end = written.load (std::memory_order_acquire);

        for (auto i = read.load (std::memory_order_relaxed); i != end; ++i)
            into.push_back (messages[i % messages.size()]);

        read.store (end, std::memory_order_release);
    }

    void discardAll() noexcept { read.store (written.load (std::memory_order_acquire), std::memory_order_release); }

private:
    std::array<Event, 8192> messages;
    std::atomic<std::uint32_t> written { 0 }, read { 0 };
};
} // namespace showmidi_sync
