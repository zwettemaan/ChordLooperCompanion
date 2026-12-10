# Modifications

ChordLooper Companion is a modified version of FM-1 Open by M-VAVE, from upstream commit `4c7496daac04a95ff10d1afdcc8f9ead2dbabc41` (FM1 Open V14, October 2026). This file is the notice of modification that GPLv3 section 5(a) asks for. The full history is in this repository's commits.

Modified by Rorohiko Ltd.:

| File | Date | Change |
|---|---|---|
| `app/midi_router.c` | 2026-12-08 | Obeys Local Control (controller 122) from USB or Bluetooth: LOCAL off with KEY OUT on, keys also sent to the requesting port, without changing or saving the panel settings. |
| `app/audio_output.c` | 2026-12-08 | USB audio to the computer at unity gain, independent of MASTER, which now sets only the speaker and headphones. |
| `app/presets.c` | 2026-12-08 | The 16 demo arrangements removed, to free program space; the two functions remain as stubs. |
| `app/screen.c` | 2026-12-08 | Factory bank removed from the preset browser; full DX7 operator editor (operator, pitch EG, COMMON pages and the algorithm diagram) removed, to free program space. |
| `README.md` | 2026-12-08 | Section about ChordLooper Companion added above M-VAVE's text. |

Added by Rorohiko Ltd.: `MODIFICATIONS.md`, `README_BUILD.md`, `docs/`, `tools/CPU-Load.html`.

All other files are M-VAVE's, unchanged, under the licences given in `LICENSE.md` and `THIRD_PARTY.md`.
