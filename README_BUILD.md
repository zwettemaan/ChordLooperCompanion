# Building ChordLooper Companion

Not part of any release package. The firmware builds on Windows x64 only; flashing works from any computer with Chrome or Edge (WebMIDI) and a USB data cable.

Checked against `sdk/Build.ps1` and `build.bat` of FM-1 Open V14 (commit 4c7496d).

## One-time setup on the Windows machine

1. Install Git for Windows, and the **x64** Microsoft Visual C++ Redistributable ([vc_redist.x64.exe](https://aka.ms/vs/17/release/vc_redist.x64.exe)), also on Windows 11 ARM64, where it installs the ARM64 runtime too. WASI SDK's `clang.exe` is an x64 program (run emulated on ARM64) and without the runtime exits with -1073741515 (0xC0000135, DLL not found) and no message. `curl.exe` and `tar.exe` come with Windows 11.
2. Install Code::Blocks 20.03 (`codeblocks-20.03-setup.exe`, without MinGW, from [codeblocks.org](https://www.codeblocks.org/downloads/binaries/)), as the Windows account that will build. Open it once and close it. JieLi's toolchain installer refuses to run without it ("No CodeBlocks information found in the registry; please install CodeBlocks first"). The build itself never uses Code::Blocks.
3. Install JieLi's toolchain **2.5.3** exactly: [installer](https://jl-update.oss-cn-shenzhen.aliyuncs.com/2.5.3.exe), [guide](https://doc.zh-jieli.com/Tools/zh-cn/dev_tools/dev_env/jl_toolchain.html). It normally lands in `C:\JL`. The build checks all 22 toolchain files against `sdk/manifest.json`; another version is refused.
   - The installer first warns, in Chinese: "This installation applies only to the current user. Make sure you have opened and closed CodeBlocks once (see the manual), otherwise the installation may fail." With step 2 done, click **OK**.
   - "Current user only": run the build under the Windows account that ran the installer.
4. Check: `Get-FileHash C:\JL\pi32\bin\clang.exe` must give `D4BC97CF421C1CCC373DD8924CE88720FF7457B3F1478D15DF4AEDA6AE923BCE`.
5. In PowerShell: `setx FM1_PI32_TOOLCHAIN C:\JL\pi32`, then open a new PowerShell.

## Build

From the repository root, in PowerShell:

| Command | Makes | Needs |
|---|---|---|
| `.\sdk\Build.ps1 -FirmwareOnly` | `build\dx7\generated\FM1_OFFICIAL_OPEN.fwsc`, the firmware image | toolchain |
| `.\build.bat --web` | `build\preview\index.html`, a browser preview of the instrument | WASI SDK 27, downloaded on first run (`FM1_WASI_SDK` reuses one) |
| `.\build.bat --package` | `build\official-web\FM1-Official-Open-Source.html`, a stand-alone workbench page carrying the firmware, plus `SHA256SUMS.txt` | toolchain, `--web` first, and `FM1_SOURCE_URL` |

`FM1_SOURCE_URL` must be the HTTPS URL of an archive of exactly the source being built: the GPL requires it, and the workbench page links to it. A moving branch page doesn't count. For an unchanged upstream build, the upstream commit archive works, for example `https://github.com/m-vave/fm1_open/archive/4c7496daac04a95ff10d1afdcc8f9ead2dbabc41.zip`. For our own builds, push and tag first, then use the tag's archive URL.

## Spike, step 1: unchanged build, flash and return

Status (2026-12-08): steps 1–6 done. Built on Windows 11 ARM64; the FM-1 (on official V16, identify `FM-1_016`) took the built page's force flash, starts, plays, and identifies as `FM-1_8000014`. Steps 7–8 to do.

On a test FM-1 only. Nothing reaches users until a way back from an interrupted flash is proven.

1. On Windows: clone `https://github.com/m-vave/fm1_open.git` (unchanged upstream), check out `4c7496d`, set `FM1_SOURCE_URL` to that commit's archive, run `.\build.bat --web` and then `.\build.bat --package`. Keep the console output.
2. Copy `build\official-web\` to the computer the FM-1 is plugged into. Compare `SHA256SUMS.txt` with the copied files.
3. Note the FM-1's current firmware (V15/V16, or whatever it runs).
4. Open M-VAVE's [workbench](https://open.m-vave.com/fm1-workbench), back up projects, voices and samples, and download the backups.
5. Open the built `FM1-Official-Open-Source.html` in Chrome, connect over USB, install. Keep the cable in until it says done.
6. Check the FM-1 starts, sounds, and that the workbench reports the expected version.
7. Return to the official firmware: V15 with M-VAVE's workbench ("return to original V15"), or V16 with M-VAVE's own flasher program (the workbench and the built page carry only V15). Check it starts and sounds.
8. Only then: start a flash and pull the cable halfway. Record exactly what the unit does on power-up and what brings it back (workbench, loader mode, button combination). Write the recovery procedure here.

## Release

Not defined yet: the version scheme (`app/version.h` holds `FM1_RELEASE_VERSION` and `FM1_UPDATE_PRODUCT`; see `docs/companion-plan.md`, "The marker"), where builds are published, and how the source archive is tagged.
