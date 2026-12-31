# ShowMIDI

A WCLAP port of [ShowMIDI](https://github.com/gbevin/ShowMIDI) by Geert Bevin (GPL-3.0-or-later, version 1.0.4, the latest release). It is not
an official build.

Build: `scripts/build-port.sh ../showmidi` in `circuit-forge`. The original has a Projucer file, `wclap/CMakeLists.txt` stands for it here. No
submodules are needed.

This is the plugin, as the original's VST3, AU and CLAP: one column with the MIDI that the host sends, which also passes on to the next plugin.
The application's list of MIDI devices isn't part of it.

## What works

`check-port.sh` passes. Tried by script in the kit's test page, in Chromium, WebKit and Firefox: messages of every kind come out as they went
in; notes, controllers, pressure, pitch bend, (N)RPN, MPE zones, song position, start, stop and the tempo of a MIDI clock are shown; both
views, pausing, resetting, every setting, the colours, loading, saving, random and default themes, resizing, sessions (also with a
window of the editor open and with damaged ones), reopening, everything also while the host has paused the audio.

## What was changed

- The module passes the MIDI on and keeps a copy in a queue, which the page's editor gets from the main thread. The original calls its editor
  from the audio thread. After 8192 messages that nobody has taken the queue drops the new ones for the page, never for the next plugin.
- The page gets the time of each message in seconds. The original's plugin uses the position in the audio block, so its tempo of a MIDI
  clock isn't right there; here it is.
- The host learns that there is something to save when a setting changes. The original doesn't tell it.
- When a session is loaded with the editor open, the button for the view shows the loaded view (`Source/SidebarComponent.cpp`).
- A theme is read from the file that the page's dialog offers, and one that can't be read changes nothing (`Source/SettingsComponent.cpp`).
- `SHOWMIDI_HEADLESS` and `SHOWMIDI_EDITOR` leave out the editor in the module and the application's window in the page.
- JUCE 8.0.18 in place of 9.

## What doesn't work

- System exclusive: the kit passes neither to nor from the host.
- Dropping a theme file on the window. "load" does the same.
- The theme for new instances is always the dark one, the original follows the system. There are no settings outside of the session.

Not tested: the page in a native host, a touch screen.
