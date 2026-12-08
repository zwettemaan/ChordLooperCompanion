# Plan: ChordLooper Companion firmware

Not built yet. Firmware for the M-VAVE FM-1 that turns it into a General MIDI sound module, a keyboard that can be used apart from its sound, and a stand-alone backing band for songs made in [ChordLooper](https://chordlooper.com). It is built on M-VAVE's FM-1 Open (this repository is a fork of it) and is GPLv3 with M-VAVE's linking exception, like FM-1 Open.

ChordLooper itself is a separate, closed-source program. It talks to this firmware only over MIDI, through the protocol described in [Protocol](#5-the-chordlooper-protocol), and starts the [firmware tool](#the-firmware-tool) as a separate program. No ChordLooper code is in this repository, and none of this repository's code is in ChordLooper.

## Requirements

1. **Compatible with the FM-1:** installs and is removed with M-VAVE's own updater, keeps the factory sounds, and returns to the official firmware.
2. **General MIDI out of the box:** program change *n* on any channel plays something close to General MIDI instrument *n*; channel 10 plays drums on General MIDI note numbers.
3. **Keys apart from the sound:** the keys can send MIDI without sounding, so the FM-1 is a keyboard and a sound module at once, independently.
4. **Backing band without a computer:** ChordLooper sends songs (its loops arranged into sections) and setlists to the FM-1; the FM-1 plays them on its own while the player plays along on its keys.
5. **Managed from ChordLooper:** install, back up, update and restore firmware, and send and fetch songs, from inside ChordLooper.
6. **A marker:** ChordLooper can tell, within a second of connecting and without disturbing anything, whether the Companion firmware is loaded, and which version.
7. **Mirror ChordLooper:** when connected, the screen shows key, bar, chord now and next, and recording; the FM-1's buttons start and stop the loop and record a layer.

## What FM-1 Open gives us

Read from this repository's source (FM-1 Open V14, October 2026):

- **Layers:** `app/` is GPL C source (about 6,000 lines: screen, MIDI routing, projects, file transfer, voice library). The sound engine and the groovebox sequencer are a binary library, `sdk/lib/libfm1_engine.a`, with its API in `app/instrument.h`, `sdk/include/fm1.h` and `sdk/include/fm1_engine_control.h`. `web/engine/` and `third_party/synth/` hold C sources of the engine for the browser preview. We change `app/`; the engine stays as it is.
- **Engine:** 8 tracks, each one sound source: DX7 FM (8 voices each), 303 bass (4), 808 drums (11 parts), PSG, pluck, or an 8-pad sampler (24 voices). 44.1 kHz, 128-frame blocks. Each track listens on one MIDI channel (default 1–7, and 10 for track 8), changeable (`groove_midi_input_set`), and has a role: NORMAL (sequencer), PLAY (live only) or OFF.
- **Sounds:** 128 DX7 voices, programs 0–127, read from a user voice library of four 32-voice banks in Flash, falling back to the original V15 factory bank built into the firmware (`app/fm_factory.inc`, Apache-2.0). DX7 single-voice and 32-voice bank SysEx import and export.
- **Local Off and KEY OUT** already exist (`app/midi_router.c`, MIDI ROUTING page): keys stop playing the internal sound and are sent out over USB and Bluetooth.
- **MIDI:** in over DIN, USB and Bluetooth LE; out over USB and BLE (DIN out on hardware that has it). MIDI clock in and out.
- **Platform API for our code** (`sdk/include/fm1.h`):
  - `fm1_app_sysex`: a hook that receives complete application SysEx frames up to 1,024 bytes. Firmware update messages are handled before it, so our protocol can't break updating.
  - `fm1_midi_post`: feeds notes into the engine's MIDI input from the control task. This is how a player of our own plays songs.
  - `fm1_midi_send` / `fm1_midi_send_port`: MIDI out, per port.
  - The panel: 27 keys (F3–G5), 14 buttons with LEDs, 7 encoders, a knob, a 240×240 RGB565 screen.
  - Flash: a user partition of 536,576 bytes (131 sectors of 4 KiB), with read, write and erase calls. Not transactional: records need a CRC and a staging sector, as `app/project.c` does.
- **Storage use today:** 16 project slots of one sector each, one staging sector and the device settings (69,632 bytes); the rest (466,944 bytes) is the sample bank, which also holds the voice library and tuning tables at its end.
- **File transfer:** FM-1 Open already has a SysEx transfer protocol of its own for projects, samples and voices (`app/transfer.c`), on the development manufacturer ID 0x7D.
- **USB identity** (seen on a Mac, December 2026): FM-1 Open's USB device is `FM1 Community`, vendor ID 0x3654, product ID 0x7756, and its audio shows as two `USB-Audio` devices made by "Jieli Technology". The official V16 firmware is `FM-1`, 0x4C4A / 0xC755, with `FM-1 Midi` and `FM-1 Audio`. ChordLooper recognises an FM-1 by `FM-1` in the port name, so it has to learn these names too, or rely on [the marker](#6-the-marker). Whether the Companion can choose its own USB names depends on the binary SDK (to find out).
- **Updater:** the standard FM-1 update protocol works over USB MIDI only, not Bluetooth (`sdk/WebUpdate.js`). The V15 recovery image, `sdk/firmware/FM-1_015.fwsc`, is Apache-2.0.
- **Program space is full.** `sdk/Package.cs` allows the app image 453,921 bytes (1 MiB flash, less the fixed 536,576-byte user partition, boot areas and a 32 KiB settings minimum), and FM-1 Open fills it to within a few hundred bytes: our second change came out 39 bytes over. All control code is already built with `-Oz`. So every Companion feature has to pay for itself in space, and large data can't go into the program: the General MIDI bank (128 voices, 16 KiB) goes into the user partition's voice library, written by ChordLooper or the firmware tool, not compiled in. From the linker map (`build/dx7/sdk.map`, December 2026): the binary engine takes 375,264 bytes, the C library about 4,800, and the open app code the rest, about 74,000: `app/screen.c` 39,957 (its texts alone 5,787), the other app files merged by LTO 24,372, `midi_router.c` 3,559, `board/panel.c` 3,254, `transfer.c` 2,780. Room for Companion features has to come from that 74,000, by dropping FM-1 Open features ChordLooper does on the computer instead. Removed so far: the 16 demo arrangements (`app/presets.c`; the preset browser now shows only the 16 user project slots) and the full DX7 operator editor (EDIT held, SCL and the operator keys on a DX7 track; Quick Edit, ENV and LFO pages stay). ChordLooper edits and sends whole voices instead. Still a candidate: the Bluetooth device scan page (`draw_ble`, about 1,300 plus texts).
- **Build:** Windows x64 only, with JieLi's PI32v2 toolchain 2.5.3 (`build.bat`, `sdk/Build.ps1`). The browser preview builds anywhere with WASI SDK.

## Design

### 1. Compatibility

"Compatible" means:

- Installed, updated and removed with the standard FM-1 updater; the firmware keeps the update family and loader FM-1 Open uses, so M-VAVE's workbench can always put the official firmware back.
- The 128 V15 factory sounds stay, as bank 1 (see below), at their usual program numbers.
- FM-1 Open's own features stay: the sequencer, projects, voice library and its file formats, so an FM-1 Open owner loses nothing by switching.
- Not: the official V16 firmware's GLOBE page. FM-1 Open has tracks, not V16's voices; ChordLooper sets the tracks up over the protocol instead, so the player never needs a setup page.

### 2. General MIDI

- **Sounds:** two banks, chosen with bank select (controller 0): **bank 0, General MIDI** (default), and **bank 1, FM-1 factory** (the V15 sounds, built into the firmware as in FM-1 Open). The General MIDI bank is 128 DX7 voices in General MIDI order, stored in the user partition's voice library (four 32-voice groups), since the program has no room for it (see "Program space is full"); ChordLooper or the firmware tool writes it there.
- **Where the 128 sounds come from** is the largest open task, and is sound design rather than code. They must be our own work or under a licence that lets us ship them in a GPL firmware: most DX7 banks circulating online have no clear origin and are out. Searched December 2026, nothing clean found:
  - `knoguchi/dx7` (Apache-2.0) has a 128-sound General MIDI set, but its NOTICE says the set is "compiled from community patch banks": the licence covers the code, not those sounds' origins.
  - `visualizersdotnl/Yamaha-DX7-patch-library` is marked CC0 but collects other people's banks, Yamaha's included; the uploader can't waive rights they don't hold.
  - The V15 factory sounds are Apache-2.0 from M-VAVE, but the `fm1-factory-presets` project traces 126 of them to known DX7 libraries. Fine as bank 1, which M-VAVE ships anyway; not a base for our own bank.

  So the bank is designed by us. A practical route: an automated search that renders candidate DX7 patches with an Apache-2.0 engine (MSFA, or `knoguchi/dx7`'s core) and scores them against reference recordings of each General MIDI instrument from a permissively licensed SoundFont (FluidR3 GM is MIT), then a person tunes the results by ear. Only our parameters ship; the reference recordings never do. The search tool is kept apart from this repository; what it finds is committed here as voice data, edited like any other source.
- **Channels:** the engine has 8 tracks, so the firmware plays at most 8 channels at once. Channel 10 always goes to an 808 drum track. The other 7 tracks are given to melodic channels as they first play, and a track whose channel has been silent longest is reused when an eighth channel starts. ChordLooper uses 4 channels (melody 1, bass 2, chords 3, drums 10), well within that. Most 16-channel General MIDI files play with a part missing; the screen says which.
- **Drums:** General MIDI drum notes are mapped onto the 808's 11 parts (bass drum 35–36, rim 37, snare 38/40, clap 39, toms 41–50, hi-hats 42/44/46, cymbals 49/51/52/55/57/59, cowbell 56); notes with no part are dropped. A sample-based General MIDI kit is possible later on the sampler track if we have samples we may ship; it would share the sample space with songs.
- **Polyphony:** 8 notes per DX7 track. Chords plus a held melody fit; sustain-pedal pads may cut notes off.

### 3. Keys apart from the sound

- The firmware obeys **Local Control** (controller 122) on any channel, from USB or Bluetooth: below 64 is LOCAL off with KEY OUT on, the keys also going to the port that asked; 64 and up turns that off again. It overrides the panel's LOCAL and KEY OUT without changing or saving them, and ends when that port goes away. *Written (`app/midi_router.c`), not yet built or tested.*
- KEY OUT defaults to on. FM-1 Open turns it on by default only on hardware with DIN MIDI out (`groove_midi_defaults` in `app/midi_router.c`), so on the FM-1, which has none, its keys send nothing until the player finds the setting.
- Power-on default: local on, so the FM-1 plays as usual on its own. ChordLooper turns it off when it connects and on again when it leaves; the setting is not saved, so a crash leaves at most one session with silent keys.
- **Sound to the computer apart from the speaker:** FM-1 Open sends one signal, after the master knob, to both the speaker/headphones and USB audio (`fm1_output_mix` in `app/audio_output.c`), so the computer's level follows the knob and the speaker can't be silenced while the computer listens. The Companion sends USB audio at full level, whatever the knob says (*written in `app/audio_output.c`, not yet built or tested*), and will have a setting, which ChordLooper can switch over its protocol, that silences the speaker and headphones.
- Keys send on channel 1 at the velocity they are played, if the hardware senses velocity (the official firmware sends a fixed 90; to check).

### 4. The backing band

**Songs are performances, not programs.** ChordLooper renders a song (chords, bass, drums, recorded takes, in sections) into a compact list of timed MIDI events; the firmware stores and plays the list. ChordLooper's own logic (chord patterns, bass and drum generation, key lock rules) stays in ChordLooper. The firmware is a player.

- **Song format:** Standard MIDI File type 0, which is public and easy to check on a computer, with:
  - marker meta events naming sections (*Intro*, *Verse*, *Chorus*), so the player can jump between them and hold one looping;
  - key signature meta events and a ChordLooper sequencer-specific meta event giving the scale and the chord for each stretch, for the screen and for keys locked to the key;
  - the program and bank changes that pick each part's sound.
- **Player:** runs in the control task, feeds events to the engine through `fm1_midi_post`, and uses PLAY-role tracks so FM-1 Open's own sequencer stays out of the way. Its timing must be checked (see [Spike](#spike)); if the control task is too coarse, the player moves to a timer.
- **On the FM-1:** a song list (encoder to browse, ▶ to start), a one-bar count-in, jump to a section, hold a section looping, mute a part to play it yourself, tempo change, keys locked to the song's key (each key moved to the nearest note of the current scale, in the firmware, by a simple table).
- **Setlists:** a named list of songs, each with options: repeat count, stop or go on to the next, count-in. A setlist moves on by itself.
- **Storage:** a 4-bar loop with three parts is about 1–2 KB as events; a 3-minute song repeats loops, but a rendered file holds every repeat, so 10–30 KB. With the sample bank given over to songs (a setting, since it erases samples), about 440 KB holds 15–40 songs. To fit more, the format can later store each loop once and a section list that repeats them; measure real songs first.
- **Takes recorded on the FM-1** (later): the player records the keys over a section and keeps the take; ChordLooper fetches it at the next connection.

### 5. The ChordLooper protocol

SysEx on our own manufacturer ID (to obtain; 0x7D only for development). The specification belongs to ChordLooper's developers, is written without reference to GPL code, and is published under a permissive licence so both sides can implement it; a copy will live here as `docs/protocol.md`. It covers:

- answering the Universal Identity Request (F0 7E *id* 06 01 F7) with our manufacturer ID, a device code and the firmware version, so ChordLooper knows which firmware it is talking to;
- setting up tracks: channel, role, source, bank and program, volume;
- reading sound names, and auditioning a sound;
- local control and status (battery, free storage, firmware version);
- sending, listing, fetching and deleting songs and setlists, in chunks with a checksum, resumable;
- transport and display: ChordLooper sends key, bar, chord now and next and recording state; the FM-1 sends its button presses back.

### 6. The marker

Three markers, from the one ChordLooper uses every time to the fallbacks:

1. **Identity Request reply (the marker):** ChordLooper sends the Universal Identity Request (F0 7E 7F 06 01 F7) on connecting. The Companion answers with our manufacturer ID, a family code meaning "ChordLooper Companion", and the firmware version (major, minor, patch, build) in the four software-revision bytes. The official V16 firmware answers no Identity Request (tested), FM-1 Open has no handler for it, so a reply with our ID is proof. No reply within 500 ms: not the Companion. Works over USB and Bluetooth.
2. **Protocol hello:** the first ChordLooper protocol message returns the same version plus the protocol version and a feature list, so ChordLooper can tell an older Companion from a newer one and hide what it can't do.
3. **Updater identity:** the firmware's update product string (`FM1_UPDATE_PRODUCT` in `app/version.h`) is what the updater's identify reports. `sdk/Build.ps1` only accepts `FM-1_8` plus six digits (FM-1 Open V14 uses `FM-1_8000014`), so it can't carry a name. A number of our own in that range would mark the Companion to the firmware tool, but only if M-VAVE's workbench still updates and restores a unit reporting it (spike; ask M-VAVE before choosing one).

Where the SDK allows, the Bluetooth name also gets a suffix (`FM-1 CL`), which shows the firmware in the system's Bluetooth list; ChordLooper never relies on it, since players can't change names back and the USB product name stays `FM-1`.

### 7. Mirror ChordLooper

When ChordLooper is connected and sends display messages, the firmware shows a ChordLooper screen: key, bar, chord now and next, recording. Buttons: play/stop, record a layer; encoders: next and previous chord, tempo. Without ChordLooper, the screen is FM-1 Open's.

### The firmware tool

ChordLooper manages firmware through a **separate program**, kept in this repository and licensed GPLv3, because the FM-1 update protocol is only implemented in GPL code (FM-1 Open's updater and Adafruit's flasher). ChordLooper starts it as a child process and reads its answers; it never links it, so ChordLooper stays closed source.

- **Commands:** `identify` (firmware name and version: the update protocol's identify, or the Identity Request); `backup` (projects, voice library, samples, songs, to a folder); `install <file>` (a `.fwsc` firmware file: Companion, official, FM-1 Open, community); `restore-factory` (the Apache-2.0 V15 image, bundled); `restore <folder>`; `songs list|send|fetch|delete`.
- **Interface:** arguments in, one JSON object per line out (progress, result, error), so ChordLooper shows progress and plain-language errors. Exit code 0 only on success.
- **Transport:** USB MIDI only for updates (as the updater requires); songs and backups over USB or Bluetooth.
- **Language:** Rust, with permissively licensed crates (for example `midir`), built for macOS, Windows and Linux next to ChordLooper.
- **Distribution:** shipped beside ChordLooper as its own executable, with its licence, a written offer or link to this repository's source, and `THIRD_PARTY.md`. ChordLooper's installer may carry it; the two stay separate programs.
- **Safety:** refuse to install unless the battery is charged or USB powered and a backup exists from the last hour; say "keep the cable in" before starting; after installing, `identify` again and report.

ChordLooper's side (the firmware manager screens) is planned in ChordLooper's own `docs/plan-fm1.md`.

## Spike

On a test unit, never one that matters:

1. Build this repository unchanged on Windows with toolchain 2.5.3; flash it; return to the official firmware with M-VAVE's workbench. Then interrupt a flash on purpose and find a way back. Nothing goes to users until recovery is proven.
2. Player timing: how often the control task runs, and the jitter of notes fed through `fm1_midi_post`. Acceptable: under 2 ms.
3. CPU: 7 DX7 tracks with 8 notes each plus the 808, without overloads (`groove_audio_stats`).
4. Free Flash and erase time when songs take the sample area; how long the screen and sound stall during writes.
5. *Answered:* the updater's identify names the running firmware without starting an update. FM-1 Open's built workbench page showed `FM-1_016` for a unit on official V16 (December 2026), and offered a force flash to migrate. After flashing our unchanged build it showed `FM-1_8000014`, the `FM1_UPDATE_PRODUCT` in `app/version.h`: the identify reports what the firmware is built with.
6. Velocity: whether the FM-1's keys sense it.
7. Whether Universal SysEx (F0 7E) reaches `fm1_app_sysex` over USB and Bluetooth, or the SDK takes it first; whether the update product string and the Bluetooth name can change without breaking the workbench.
8. Which community firmware sends MIDI from its keys and obeys Local Control, for ChordLooper's firmware table.

## Phases

| Phase | What |
|---|---|
| 1 | Spike; the firmware tool's `identify`, `backup`, `install`, `restore-factory` (useful with any firmware) |
| 2 | Companion v1: the marker (Identity reply, update product string), Local Control, track setup over the protocol, General MIDI channel map and drum map, General MIDI bank (first sounds; the rest follows) |
| 3 | Songs and setlists: storage, player, song list and playing screen, `songs` commands |
| 4 | Mirror ChordLooper; takes recorded on the FM-1 |

## Open questions

- The repository's public home and final name (working name: ChordLooper Companion).
- A SysEx manufacturer ID of our own: from the MIDI Association, a one-time fee (US$240 as of its October 2025 policy; IDs are now permanent, no yearly renewal). A three-byte ID (00 *xx* *yy*); every message then carries the extra two bytes.
- Who designs the General MIDI sounds, and whether a sample drum kit is worth its storage.
- Whether to ask M-VAVE for a description of the update protocol (it would let other tools implement it without GPL code) and to list the Companion in their workbench.
- Whether DIN MIDI out exists on any FM-1 hardware revision.

## Licence

As FM-1 Open: our changes to `app/` and the firmware tool are GPLv3 only, with the linking exception in `LICENSE.md`; the binary SDK, boot images and third-party code keep the terms in `THIRD_PARTY.md`. Distributed builds come with `LICENSE.md`, `THIRD_PARTY.md` and the matching source and build scripts.
