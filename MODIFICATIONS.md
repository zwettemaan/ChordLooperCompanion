# Modifications

ChordLooper Companion is a modified version of FM-1 Open by M-VAVE, from upstream commit `4c7496daac04a95ff10d1afdcc8f9ead2dbabc41` (FM1 Open V14, October 2026). This file is the notice of modification that GPLv3 section 5(a) asks for. The full history is in this repository's commits.

Modified by Rorohiko Ltd.:

| File | Date | Change |
|---|---|---|
| `app/midi_router.c` | 2026-12-08 | Obeys Local Control (controller 122) from USB or Bluetooth: LOCAL off with KEY OUT on, keys also sent to the requesting port, without changing or saving the panel settings. |
| `app/audio_output.c` | 2026-12-08 | USB audio to the computer at unity gain, independent of MASTER, which now sets only the speaker and headphones. |
| `README.md` | 2026-12-08 | Section about ChordLooper Companion added above M-VAVE's text. |

Added by Rorohiko Ltd.: `MODIFICATIONS.md`, `README_BUILD.md`, `docs/`.

All other files are M-VAVE's, unchanged, under the licences given in `LICENSE.md` and `THIRD_PARTY.md`.
