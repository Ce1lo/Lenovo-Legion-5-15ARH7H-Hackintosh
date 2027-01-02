# Lenovo Legion 5 15ARH7H (82RD) — macOS Tahoe OpenCore EFI

<p align="center">
  <b>Language / Ngôn ngữ:</b> &nbsp; <b>English</b> &nbsp;|&nbsp; <a href="README.vi.md">Tiếng Việt</a>
</p>

![macOS Tahoe 26.7.4](https://img.shields.io/badge/macOS-Tahoe%2026.7.4%20(25G429)-111827?logo=apple&logoColor=white)
![OpenCore](https://img.shields.io/badge/OpenCore-Bootloader-2563EB)
![GPU](https://img.shields.io/badge/RTX%203060%20Laptop-Metal%204%20(NVDriver)-76B900?logo=nvidia&logoColor=white)
![Backlight](https://img.shields.io/badge/PWM%20Backlight-nvkms%20Native-10B981)
![Sleep](https://img.shields.io/badge/Sleep-S0ix%20Modern%20Standby-6366F1)
![Wi-Fi](https://img.shields.io/badge/Intel%20AX210-Wi--Fi%20%2B%20AWDL-0071C5?logo=intel&logoColor=white)
![GitHub Stars](https://img.shields.io/github/stars/Ce1lo/Lenovo-Legion-5-15ARH7H-Hackintosh?style=flat&color=f59e0b)

Fully sanitized OpenCore EFI, ACPI hotpatch sources (`.dsl`), and post-install daemons for running **macOS Tahoe 26.7.4 (`25G429`)** on the **Lenovo Legion 5 15ARH7H (`82RD`)** in **dGPU-only mode (RTX 3060 Laptop 6GB)** powered by **NVDriver**.

> **Warning:** All personal identifiers (`MLB`, `ROM`, `SystemSerialNumber`, `SystemUUID`, and `bluetoothInternalControllerInfo`) have been scrubbed and replaced with placeholders in `EFI/OC/config.plist`. **Generate your own unique SMBIOS values before booting or signing in to Apple services.**

---

## Screenshots

Real macOS screenshots captured directly from this Lenovo Legion 5 15ARH7H (personal name, Apple Account avatars, and Serial Number redacted):

| System Information — RTX 3060 Metal 4 & 165Hz HiDPI | System Settings — Native Brightness & 165Hz |
| :---: | :---: |
| ![System Information Metal 4](docs/system-info-metal4.png) | ![Displays Native Brightness](docs/displays-brightness.png) |

| About This Mac — Ryzen 5 6600H & Tahoe 26.7.4 | Companion App — [LegionToolkit-macOS](https://github.com/Ce1lo/LegionToolkit-macOS) |
| :---: | :---: |
| ![About This Mac](docs/about-this-mac.png) | ![Legion Toolkit Menu Bar](docs/legion-toolkit-menubar.png) |

| Legion Toolkit Dashboard — HiDPI & `165 Hz` Control |
| :---: |
| ![Legion Toolkit Dashboard](docs/legion-toolkit-dashboard.png) |

---

## Key Highlights

- **RTX 3060 Laptop 6GB — Full Metal 4 Acceleration + AV1 HW Decode** via [`Ce1lo/NVDriver`](https://github.com/Ce1lo/NVDriver/tree/mega/9e3601a-all-prs) (`mega/9e3601a-all-prs` `0dd9ca4`: upstream `master 9e3601a` PR `#97–#100` incl. AV1 `NVVideoDecodeMask=11` + PR `#87–#91`, `#80`, `#101`, `NVRMOpen.kext` + `NVGeForce.kext` in AuxKC, native HDMI/DP audio via `NVHDADevice`, **`130 W` TGP** via `nvrmtgp=1`, **`0.085s` / `140.79 iter/s`** Metal FMA x12 — `+78.7%` over `80 W` baseline, 0 `WindowServer` crashes, plus `vc_tabs` shutdown handback guard in `NVDisplayAttributes.cpp` when `2560×1440` exceeds the boot console width).
- **Native 5-Tile Retina HiDPI Scaling in System Settings** via [`Ce1lo/Skalea`](https://github.com/Ce1lo/Skalea/tree/fix/five-tile-qhd-fhd) (`fix/five-tile-qhd-fhd` `d95ec0b`, forked from `ConradZn/Skalea`, tracked in [`ConradZn/Skalea#7`](https://github.com/ConradZn/Skalea/issues/7)): patches `MonitorPanel.framework` `-[MPDisplay determineTrimmedModeList]` (`+0x60f: 0x03 → 0x02` and NOP at `+0x7a5`) so native Retina scaling chiclets stay visible on `2560×1440` QHD and `1920×1080` displays (`isHiDPI=1`, `hqChic=1`, `def=1920x1080`, replacing legacy `DisplayProductID-a2d` `3840×2160` override).
- **Fast Async Ring NVK Vulkan `1.4.368` + OpenGL 4.6 Zink (ABI v2):**
  - Replaced per-frame sync buffer/pool/fence churn in `nvk_darwin_wsi.mm` & `nvk_zink_frontend.c` with a 2-slot async `PresentRing`, `CFRetain`-guarded `IOSurfaceID` userptr cache, `nvk_wsi_drain_zink` swapchain drain (eliminates `Xid 31 FAULT_PTE` on fullscreen↔borderless), and 2-slot deferred fence ring.
  - Verified live on **Minecraft `26.4.1` NeoForge (`ChillCraft` 70+ mods + `Sodium 0.9.4 + Iris 1.12.5 + DistantHorizons`)** via OpenGL 4.6 Zink (`mesa_glthread=true`, `MESA_NO_ERROR=true`, `-Xmx6144M`): 0 crashes / 0 Xids, `~60 FPS` ComplementaryUnbound Medium shader, `~120+ FPS` no shader.
  - *(Note: 2 upstream issues documented during testing — `nvair2nir` missing `air.write_texture_2d.device_coherent.v4f32` via MoltenVK, and `Xid 13 Misaligned Address @ 0xc81ab60` on MC `26.4.1` RenderPearl native Vulkan.)*
- **Dual-GPU Mode Switcher (`RTX 3060` ↔ `Radeon 660M` Hybrid):**
  - **Radeon 660M (`Metal 3`)** via [`Ce1lo/Radeonized`](https://github.com/Ce1lo/Radeonized/tree/feat/legion-82rd) (`feat/legion-82rd` `0e34bb2`: `v2.0.2` + `165 Hz` native scheduler tick fix `6065 µs`, dedicated `82RD` board profile `1002:1681` / `17aa:3afe` enabling HiDPI/display-sleep/EDID defaults, `RBFBModeCount=8` `165–48 Hz`, `1 GB UMA` clearing `33.75 MB` fragmentation errors, `10/10` new `82RD` hosttests pass).
  - **[`Ce1lo/LegionDGPUOff`](https://github.com/Ce1lo/LegionDGPUOff)** (`1.0.0`): powers off RTX 3060 (`01:00.0`) into Optimus `D3cold` (`VID 0xFFFF`, `GSTA 0`) *only* when `-nvrmoff` is set — drops battery draw from **`-59.25 W` → `-42.84 W` (`660M`) → `-21.76 W` (`660M` + `LegionDGPUOff`, `49.4°C`, `-37.49 W` / `-63.3%`!)**.
- **1-Click Switcher & Win+P Project Mode HUD (`⌃⌥P`)** inside [`Ce1lo/LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) (`3a97d04`):
    - Dual-GPU switcher (`scripts/legion-gpu-mode.sh`) toggling `config.plist`, `DeviceProperties`, `RembrandtGPU.kext`, `LegionDGPUOff.kext`, `boot-args`, and `s0ix-arm.sh` `d3=` symmetrically, plus the **Radeon 660M (`Radeonized`)** telemetry & `LegionDGPUOff` section (`scripts/legion-660m-verify.sh`, `8d79470`) and decoupled `debug.nvrm.d3_mode` / `boost_mode` sysctl checks (`3a97d04`).
    - **Windows `Win+P`-style Project Mode HUD (`⌃⌥P`)** with temporary Carbon navigation hotkeys (`↑/↓/Tab/Enter/Space/Esc`), 4 modes (**PC screen only / Duplicate / Extend / Second screen only**), true built-in display disconnect (`CGSConfigureDisplayEnabled(false)` + `dsyp=0` cutting the `3840×2160` HiDPI buffer & cursor trap), auto-reconnect on external unplug, guard preventing `.pcOnly` from disabling the last external display when no built-in panel is online (`3a97d04`), and persistent `(x, y)` + Main Display layout memory (`vendor-model-serial`).
    - Relaxed AC telemetry polling (`2s → 4s`, `8s` battery) cutting app CPU **`15.2% → 1.2–4.1%`**, plus `FanAuthorization` `CDHash` pinning note for custom fan curves (`4600 RPM`).
- **True Native RTX 3060 PWM Hardware Brightness (`AppleBacklightDisplay` + working `F5`/`F6` keys)** via [`ACPI-Source/SSDT-NBCI-BL.dsl`](ACPI-Source/SSDT-NBCI-BL.dsl):
  - Fixes Lenovo's `NBCI` `Arg2 == 0x14` (`GETBACKLIGHT`) returning `Package (0x20)` with trailing uninitialized elements by returning a tight `Package (0x07)` (Darwin-only).
  - Routes EC brightness queries `_Q11`/`_Q12` → `\_SB.PCI0.GPP0.PEGP.EDP0` (`0x87`/`0x86`) + `VPC0` (`0x80`).
  - Surgically renames `\OSTP` → `\XOST` to set `\TPOS = 0x70` and `EC0.OSTY = 0x06` (Win10/11 OS mode) on Darwin only — leaving `OSTB`/`HPET._STA`, global `_OSI`, S0ix, and Windows untouched — so Lenovo's EC emits `_Q11`/`_Q12` for hardware **`F5`/`F6` keys** (verified live: `BrightnessPanel = EDP0`, smooth native macOS brightness HUD).
- **Working Modern Standby (`S0ixSleep`)** on **AC and Battery** ([`Ce1lo/S0ixSleep`](https://github.com/Ce1lo/S0ixSleep/tree/feat/amd-rembrandt-s0ix) `31488b8`: `wait=2`, `amd_cstate=2` CC6 `core_mw = 0 mW`, `period=250`, `dark_quiet=1`, `d3=35:00.0,03:00.0`, `l12=00:01.2,00:02.4,00:02.2`, `amd_pmc=1` SMU `69.63.79` `OS_HINT`, `safety=0`, `ec_wake=15,32`), turning off power-mode LED and waking cleanly via power button (`_Q32`) or lid open (`_Q15`).
- **True Hardware Optimus `D3cold` in Sleep (`nvrmd3=cold`)** via [`Ce1lo/NVDriver`](https://github.com/Ce1lo/NVDriver/tree/feat/nvrmd3-s0ix-sleep) (`30b458c`; upstream PR [`lzhoang2801/NVDriver#101`](https://github.com/lzhoang2801/NVDriver/pull/101) for `#81`) — cuts RTX 3060 power during S0ix (`~27.8 W` / `43.4%/h` → `~6.5 W` / `~10%/h`, saving **`~21 W`**) and exposes runtime sysctls `debug.nvrm.boost_mode` (`0`=Eco, `1`=Always, `2`=Apps) and `debug.nvrm.d3_mode` (`0`=Off, `1`=D3hot, `2`=D3cold).
- **CPU Performance Unlock (`ReYogaSMC v2.2.4-beta.1`):** Hardware-tested on `82RD` (diagnostics submitted to `hoaug-tran/ReYogaSMC#29`); custom fan curve & writing sustained/peak limits (`60/70 W`) unlocks Ryzen 5 6600H from EC `25 W` fallback cap (`12T: 2.279s / 2.66 GHz` → **`0.658s / 4.10 GHz / 50.9 W` — `3.46×` faster**).
- **CPU Cooling & Zen 3+ Power Management** via tuned `AMDZenPM.kext` (`EPP = 200`, `GovernorPeriodMs = 20`, `UtilHeadroomPct = 112`, `UpThreshold = 85`, `DownThreshold = 25`, `IdleThresholdUs = 30`) + [`Scripts/zenpm_ctl.c`](Scripts/zenpm_ctl.c) userspace helper for live Boost/EPP switching (`CC6` ~`80–84%`, pkg power dropped `39.6 W → 26.1 W` on idle/light load).
- **4-Zone RGB Keyboard Fix** via `ITE8295Interface1Block.kext` (blocks `IOUSBHostInterface@1` on `048d:c975`, eliminating `0xe00002ed` errors so ReportID `0xCC` works in `LegionToolkit-macOS`).
- **False `ExpressCard.menu` Menubar Icon Fixed** via macOS Tahoe `IOPCIFamily` `IOPCIIsHotplugPort` patch (`0x21 → 0x00`), suppressing false `IOPCIHotPlug`/`IOPCIEjectable` flags on AMD Root Ports (`GPP0@1,1` and `GP11@3,1`).
- **Clean Boot Logo, Zero Red Flash & Full BAR1** via `ResizeAppleGpuBars = 8` + `nvrmbar1=max` (`NVBar1Length = 8 GB`, `NVBar1StaticBytes = 5.71 GB`, `NVBar1WcRingCap = 5.67 GB`) and `NVDisplayHeadEngine` pre-update framebuffer clear (`Ce1lo/NVDriver` `legion/mega-5ad475b-20261230`).
- **Native Vulkan 1.4 (`nvkmd_darwin`) + OpenGL 4.6 (Zink/CGL)** & `-march=znver3` userspace (`NVMTLDriver` / `NVAir2Nak` / `NVVADriver`, WindowServer CBC compression, burst-gated adaptive GPU P-state boost `nvrmboost=apps` / `nvrmboost_thresh=8`).
- **Intel AX210 Wi-Fi, AWDL / AirDrop & Bluetooth** via [`Ce1lo/ForbiddenItlwm`](https://github.com/Ce1lo/ForbiddenItlwm) (`v0.8.0` + PR `#196` `DVACT_WAKEUP` retry) + `BTLEAdvFixup` (`v0.9.15` + PR `#212` process-private COW `SIGBUS` fix + `-btleadvlemouse`) + `IntelBluetoothFirmware` + `BlueToolFixup` + auto-healing [`Scripts/ax210-bt-watch.sh`](Scripts/ax210-bt-watch.sh) v2 daemon (recovers both post-S0ix wake wedges and runtime `bluetoothd` crash-loops / `FoundBluetoothInterfaces() returned false` via [`Scripts/legion_bt_reset.c`](Scripts/legion_bt_reset.c), with 6s timeout & 90s cooldown).
- **Realtek RTL8111 Ethernet (`v3.0.2`)**.
- **Lenovo EC/WMI Telemetry & Custom Mode (`0xFF`)** via [`Ce1lo/ReYogaSMC`](https://github.com/Ce1lo/ReYogaSMC) (`IdeaVPC`) and companion Universal macOS app [`Ce1lo/LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS).
- **Realtek ALC257 Audio** (`alcid=18`, `alcverbs=1`, `AppleALC` + `SimpleHDA`) with automatic 3.5mm CTIA headset jack recovery after S0ix wake ([`Scripts/alc257-jackfix.sh`](Scripts/alc257-jackfix.sh)).

---

## Hardware Specifications

| Component | Details |
|---|---|
| **Model** | Lenovo Legion 5 15ARH7H (`82RD`), BIOS InsydeH2O `JUCN68WW` |
| **CPU** | AMD Ryzen 5 6600H (6C/12T Rembrandt, Zen 3+) |
| **iGPU** | AMD Radeon 660M (`1002:1681`, `PciRoot(0x1)/Pci(0x8,0x1)/Pci(0x0,0x0)`) — **Disabled** (`-rbgpuoff`) |
| **dGPU** | NVIDIA GeForce RTX 3060 Laptop 6GB (`10de:2560`) — **Active via `NVDriver` (Metal 4)** |
| **Display** | BOE 15.6" `NE156QHM-NY4` `2560×1440 @165Hz` (eDP, HiDPI scaled supported, `nvkms` PWM backlight) |
| **Memory** | 16 GB DDR5 |
| **Audio** | Realtek ALC257 (`alcid=18`, `alcverbs=1`, `AppleALC` + `SimpleHDA`) |
| **Wi-Fi / BT** | Intel AX210 (`ForbiddenItlwm` + `IntelBluetoothFirmware` + `BlueToolFixup` + `BTLEAdvFixup`) |
| **Ethernet** | Realtek RTL8111 (`RealtekRTL8111.kext`) |
| **Keyboard** | USB HID `ITE Device(8910)` (`048d:c102`) |
| **SMBIOS** | `MacBookPro16,1` |

---

## What Works & Known Caveats

### Working
- RTX 3060 Laptop 6GB Metal 4 acceleration + AV1 HW decode (`NVDriver` [`mega/9e3601a-all-prs`](https://github.com/Ce1lo/NVDriver/tree/mega/9e3601a-all-prs) `0dd9ca4`: upstream `master 9e3601a` PR `#97–#100` incl. AV1 `NVVideoDecodeMask=11` + PR `#87–#91`, `#80`, `#101`, `vc_tabs` shutdown handback guard, Optimus `D3cold` saving ~`21 W` in sleep, runtime `debug.nvrm.boost_mode`/`d3_mode` sysctls, ABI v2, `-march=znver3` userspace, WindowServer CBC VRAM compression, burst-gated adaptive GPU boost `nvrmboost=apps`, boot red-flash fix, and fast async ring NVK Vulkan `1.4.368` + OpenGL 4.6 Zink at `/Library/Application Support/NVK.bundle`)
- Native 5-tile Retina HiDPI scaling directly in System Settings → Displays ([`Ce1lo/Skalea`](https://github.com/Ce1lo/Skalea/tree/fix/five-tile-qhd-fhd) `d95ec0b`, issue [`ConradZn/Skalea#7`](https://github.com/ConradZn/Skalea/issues/7))
- 4-Zone RGB keyboard (`ITE8295Interface1Block.kext` unblocking ReportID `0xCC` with 0 `0xe00002ed` errors)
- Smart LoDPI↔HiDPI switching via [`LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) (`bootLoDPIThenHiDPI` + opt-in `batteryLoDPISaver`)
- No false `ExpressCard.menu` ("Power off Card") menubar icon (`IOPCIIsHotplugPort` Tahoe patch verified: `ExpressCard NOT loaded!`)
- Native RTX 3060 hardware PWM brightness slider **and hardware `F5`/`F6` keys** (`AppleBacklightDisplay`, `BrightnessPanel = EDP0`, `OSTP -> XOST` `TPOS=0x70` / `EC0.OSTY=0x06`, `_Q11`/`_Q12` → `PEGP.EDP0`)
- Internal `2560×1440` panel at `165Hz` + HiDPI scaling (including `1920×1080 HiDPI @ 165Hz` via `3840×2160` override)
- Modern Standby (`S0ixSleep`) sleep/wake on AC and Battery (`amd_cstate=2` CC6 `core_mw = 0 mW`, `period=250`, `d3=35:00.0,03:00.0`, `l12=3/3` PCIe links, `amd_pmc=1` SMU `69.63.79` `OS_HINT`, ~`3.65 W` SoC package power)
- CPU cooling & Boost/EPP tuning (`AMDZenPM` + `zenpm_ctl.c`)
- Intel AX210 Wi-Fi (`ForbiddenItlwm` `v0.8.0` + PR `#196` `DVACT_WAKEUP` retry + on-demand AWDL + `AirPodsMode` from PR `#178`) & Bluetooth (`BTLEAdvFixup` `v0.9.15` + PR `#212` COW + `-btleadvlemouse`)
- Realtek ALC257 speakers & 3.5mm combo jack (auto-recovered after S0ix wake)
- Realtek RTL8111 Ethernet (`v3.0.2`)
- Lenovo EC/WMI sensors, Conservation Mode, FnLock, Custom Mode (`0xFF`), and CPU/GPU limits via `ReYogaSMC` `v2.2.4` ([`feat/legion-cpu-limit-writes`](https://github.com/Ce1lo/ReYogaSMC/tree/feat/legion-cpu-limit-writes), PCI `17aa:3afe` `pci_matched`; upstream read-only diagnostics [PR `#28`](https://github.com/hoaug-tran/ReYogaSMC/pull/28) merged, profile-gated CPU write [PR `#30`](https://github.com/hoaug-tran/ReYogaSMC/pull/30) **merged** `99429f0` with 5/5 `82RD` hardware tests passed) and companion app [`LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) (`3a97d04`: Win+P Project Mode HUD `⌃⌥P` with persistent layout memory, built-in disconnect & `.pcOnly` last-display guard, Radeon 660M (`Radeonized`) telemetry section, decoupled `d3_mode`/`boost_mode` sysctl checks, relaxed AC/battery polling `15.2% → 1.2–4.1%` CPU, **NVIDIA** telemetry/control tab, **Auto-Eco on Battery** 60Hz HiDPI + GPU Eco, Lighting tab deadlock fix, 2-tier colored MenuBar telemetry & SwiftUI popover, `Fn+Q` Custom `0xFF` hook + colored HUD, AMDZenPM Sub-Profiles, Display HiDPI/Hz/Overdrive, hybrid ScrollFlip, and Caffeinate)

### Caveats / Notes
- **S0ix power draw:** Modern Standby on Rembrandt with `D3cold` + `amd_cstate=2` + `d3` + `3× l12` + `amd_pmc=1` drops `core_mw` to **`0 mW`** and SoC package power to ~**`3.65 W`** (`~6.5 W` total battery drain vs `~27.8 W` baseline before `nvrmd3=cold`). Remaining uncore draw is largely driven by attached USB hubs/dongles and un-gated FCH blocks.
- **External display wiring (`660M` mode):** On Legion 5 `82RD`, HDMI and all USB-C DisplayPort outputs are hardwired to the RTX 3060 dGPU, so `660M`-only mode drives the internal eDP panel only.
- **Shutdown console safety:** Keep `UEFI.Output.Resolution = "Max"` (`ForceResolution = False`) and omit `-v` from `boot-args` alongside `NVDriver` `0dd9ca4` to avoid `vc_tabs` / `vcputc_options` page-fault panics when `IONVMeFamily` prints during shutdown.
- **External display hotplug:** An external HDMI unplug topology fix (`#68`, [`fix/hdmi-unplug-topology`](https://github.com/Ce1lo/NVDriver/tree/fix/hdmi-unplug-topology)) is included in `legion/mega-7936f1f-metal4-rt-av1` and pending field testing.
- **`ExpressCard.menu` menu bar icon (FIXED):** Fixed at kernel root cause via `Kernel -> Patch` `Legion5 | IOPCIIsHotplugPort | Suppress false ExpressCard hotplug on AMD Root Ports | 26.0+` (`83e04041bc21000000 → 83e04041bc00000000` on `com.apple.iokit.IOPCIFamily`, Tahoe `25.0.0–25.99.99`).
- **Chromium / Electron GPU acceleration:** Ensure `ANGLE_FEATURE_OVERRIDES_DISABLED=disableMetalOnNvidia` is set before launching apps (`com.lzhoang2801.nvdriver.angle.plist` + `~/.zshrc`), dropping `gpu-process` from ~`91–100%` software CPU down to `10.4%` Metal GPU CPU. If an app auto-reopens too early at login and falls back to `--use-gl=disabled`, quit (`Cmd+Q`) and reopen it once.

---

## Benchmarks (Before vs After Optimization)

Real measurements captured on this Lenovo Legion 5 15ARH7H (`macOS Tahoe 26.7.4 / 25G429`, `1728×972 @165Hz HiDPI`, backing `3456×1944`):

| Metric | Phase 0 Baseline | Post-Optimization (Verified) |
|---|---|---|
| **Antigravity `gpu-process`** | `--use-gl=disabled` (`91–100%` CPU) | Metal GPU (`10.4%` avg CPU, `86 MB` RSS — **~9× lower**) |
| **CPU `CC6` Residency (`EPP=32`)** | `68.8%` | `78.5%` avg (peak `83.4%`) |
| **CPU Package Power (`EPP=32`)** | `39.6 W` | `33.0 W` avg (`-16.7%`, min `29.0 W`) |
| **Metal `3456×1944` HiDPI Render** | *(not measured)* | **`513.8 FPS`** (`1.946 ms/frame`, 200 frames, 0 resets) |
| **MPS GEMM `2048×2048` (FP16 / FP32)** | `144.9 ms` / `109.0 ms` | Best **`135.6 ms` / `100.2 ms`** *(median `141.7 / 111.6 ms` live; Phase 3 idle `131.3 / 91.6 ms`)* |
| **Vulkan 1.4 (`nvkmd_darwin`)** | Not installed | **PASS** (`0.42s`, 7/7 suites, 1500 GPFIFO chains, 0 deadlocks) |
| **OpenGL 4.6 (`Zink` / `NVK`)** | Not installed | **PASS** (`0.86s`, `GL 4.6 / GLSL 4.60`, `RGBA=(51,153,204,255)`) |
| **4-Zone RGB (`048d:c975`)** | `0xe00002ed` errors | **`0` errors** (`ITE8295Interface1Block.kext`, ReportID `0xCC`) |
| **Menubar `ExpressCard.menu`** | Shown ("Power off Card") | **Removed** (`IOPCIIsHotplugPort` patch, `NOT loaded`) |
| **GPU `nvrmtgp=1` Metal FMA x12** | `0.152s` (`78.77 iter/s`, `80 W`, `apps`) | **`0.085s` (`140.79 iter/s`, `130 W`, `mega/9e3601a-all-prs` — `+78.7%`)** |
| **Minecraft `26.4.1` Zink (GL 4.6)** | Sync present (`2.76–5.95 ms` swap) | **Fast async `PresentRing`** (`~60 FPS` Medium shader, `~120+ FPS` no shader, 0 Xids) |
| **`LegionToolkit.app` Idle CPU** | `15.2%` (`2s` AC polling) | **`1.2–4.1%`** (`4s` AC / `8s` battery polling) |
| **CPU `12T` (`cpu_bench.py`)** | `2.279s` (`2.66 GHz`, `25 W`, `EPP=200`) | **`0.658s` (`4.10 GHz`, `50.9 W`, `EPP=0` — `3.46×`)** |
| **Battery Draw (Unplugged, Light)** | `-59.25 W` (`RTX 3060`, `165Hz`, `69.1°C`) | **`-21.76 W` (`660M` + `LegionDGPUOff`, `60Hz`, `49.4°C` — `-63.3%`)** |
| **S0ix Sleep Battery Drain** | `~27.8 W` (`43.4%/h`, no `nvrmd3`) | **`~6.5 W`** (`~10%/h`, Optimus `D3cold` — **`~21 W` saved**) |
| **S0ix `core_mw` / `pkg_mw` / `l12`** | `79 mW` / `4256 mW` / `0/3` | **`0 mW`** (`amd_cstate=2` CC6) / **`3661 mW`** (`amd_pmc=1`) / **`3/3` links** |
| **Boot Red Flash / GPU Resets** | Red flash on boot | **0 red flash**, `NVChannelResetGen = 0` |
- **ACPI Root Path:** Because `PCI0._UID` is `1` on this laptop, `DeviceProperties` paths use **`PciRoot(0x1)/...`**, **not** `PciRoot(0x0)/...`.
- **Dual-boot safety:** Keep Windows' separate EFI partition (`SYSTEM_DRV`) untouched.

---

## Before Booting (Required)

1. **Generate unique SMBIOS values** using [GenSMBIOS](https://github.com/corpnewt/GenSMBIOS) for `MacBookPro16,1` and replace these placeholders in `EFI/OC/config.plist` → `PlatformInfo` → `Generic`:
   - `MLB`: `M0000000000000001`
   - `ROM`: `112233445566`
   - `SystemSerialNumber`: `C02XXXXXXXXX`
   - `SystemUUID`: `00000000-0000-0000-0000-000000000000`
2. **BIOS settings (`JUCN68WW`):**
   - **Discrete Graphics** mode (dGPU active)
   - Secure Boot: **Disabled**
   - Fast Boot: **Disabled**
   - Keep Modern Standby default (do **not** force S3 unless testing independently)
3. **dGPU driver (`NVDriver`):**
   - `NVRMOpen.kext` and `NVGeForce.kext` are installed to `/Library/Extensions/` and linked into `/Library/KernelCollections/AuxiliaryKernelExtensions.kc` (AuxKC), **not** injected from `EFI/OC/Kexts/`.
   - Use the branch/build with `kIOFBNotifyDidPowerOff` / `kIOFBNotifyWillPowerOn` for fast pre-sleep transitions (~15–25s).

---

## Repository Structure

```text
.
├── EFI/                              # Sanitized OpenCore EFI folder
│   └── OC/
│       ├── ACPI/                     # Compiled SSDTs (incl. SSDT-NBCI-BL.aml)
│       ├── Kexts/                    # Bundled kexts (AMDZenPM tuned, ITE8295Interface1Block.kext)
│       └── config.plist              # Sanitized config (PciRoot(0x1), ACPI patches)
├── ACPI-Source/                      # Readable ASL sources (.dsl)
│   ├── SSDT-GPRW.dsl                 # Suppress instant-wake GPEs
│   ├── SSDT-NBCI-BL.dsl              # RTX 3060 NBCI PWM backlight + _Q11/_Q12 + OSTP/OSTY
│   ├── SSDT-S0IX-LEGION.dsl          # Modern Standby PEP _DSM (Darwin only)
│   └── SSDT-S3.dsl                   # Sleep helper
├── Scripts/                          # Post-install daemons & CLI helpers
│   ├── s0ix-arm.sh                   # Auto-arms S0ixSleep on boot
│   ├── com.local.s0ixsleep.plist     # LaunchDaemon for s0ix-arm.sh
│   ├── alc257-jackfix.sh             # Restores ALC257 CTIA headset verbs after wake
│   ├── com.local.alc257jackfix.plist # LaunchDaemon for alc257-jackfix.sh
│   ├── ax210-bt-watch.sh             # Auto-heals AX210 BT (S0ix wake + runtime crash-loop)
│   ├── com.local.ax210btfix.plist    # LaunchDaemon for ax210-bt-watch.sh
│   ├── legion-panel-power.c          # CLI to disconnect/reconnect built-in eDP display
│   ├── zenpm_ctl.c                   # Root CLI helper for AMDZenPM Boost/EPP control
│   └── legion_bt_reset.c             # Intel AX210 BT USB re-enumeration helper
└── docs/                             # Real redacted macOS screenshots
    ├── system-info-metal4.png        # System Information (RTX 3060 6GB, Metal 4, 165Hz)
    ├── displays-brightness.png       # Native brightness slider & 165Hz
    ├── about-this-mac.png            # About This Mac (Serial redacted)
    └── legion-toolkit-menubar.png    # LegionToolkit menu bar popover
```

---

## Post-Install Daemons & Helpers

### 1. `S0ixSleep` Auto-Arm Daemon
```bash
sudo install -o root -g wheel -m 755 Scripts/s0ix-arm.sh /usr/local/bin/s0ix-arm.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.s0ixsleep.plist /Library/LaunchDaemons/com.local.s0ixsleep.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.s0ixsleep.plist
```

### 2. `ALC257` 3.5mm Headset Wake Recovery Daemon
```bash
sudo install -o root -g wheel -m 755 Scripts/alc257-jackfix.sh /usr/local/bin/alc257-jackfix.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.alc257jackfix.plist /Library/LaunchDaemons/com.local.alc257jackfix.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.alc257jackfix.plist
```

### 3. `AMDZenPM` Live Cooling Helper (`zenpm-ctl`)
```bash
clang -O2 Scripts/zenpm_ctl.c -framework IOKit -framework CoreFoundation -o zenpm-ctl
sudo install -o root -g wheel -m 755 zenpm-ctl /usr/local/bin/zenpm-ctl
```

### 4. Intel AX210 Bluetooth Reset & Auto-Heal Daemon (`legion-bt-reset` + `ax210-bt-watch`)
```bash
clang -O2 Scripts/legion_bt_reset.c -framework IOKit -framework CoreFoundation -o legion-bt-reset
sudo install -o root -g wheel -m 755 legion-bt-reset /usr/local/bin/legion-bt-reset
sudo install -o root -g wheel -m 755 Scripts/ax210-bt-watch.sh /usr/local/bin/ax210-bt-watch.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.ax210btfix.plist /Library/LaunchDaemons/com.local.ax210btfix.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.ax210btfix.plist
```

### 5. Built-in Display Disconnect CLI (`legion-panel-power`)
```bash
clang -O2 Scripts/legion-panel-power.c -framework IOKit -framework CoreFoundation -framework CoreGraphics -o legion-panel-power
sudo install -o root -g wheel -m 755 legion-panel-power /usr/local/bin/legion-panel-power
```

---

## Support

> If this EFI, ACPI hotpatch, or benchmark data saved you debugging time on your Legion 5 `15ARH7H` (`82RD`), please consider giving a ⭐ to this repo and its companion app [`LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) — it helps other Legion Hackintosh users find the project and motivates further updates!

---

## Credits & Upstream Projects

- [Acidanthera](https://github.com/acidanthera) — OpenCorePkg, Lilu, VirtualSMC, AppleALC, BrightnessKeys, RestrictEvents, NVMeFix
- [NVDriver](https://github.com/Ce1lo/NVDriver) (fork of upstream `lzhoang2801` / GSP-RM macOS NVIDIA driver stack)
- [ForbiddenItlwm](https://github.com/Ce1lo/ForbiddenItlwm) (fork of [`retropineaple/ForbiddenItlwm`](https://github.com/retropineaple/ForbiddenItlwm))
- [ReYogaSMC](https://github.com/Ce1lo/ReYogaSMC) — Lenovo EC/WMI kext & VirtualSMC plugin
- [Skalea](https://github.com/Ce1lo/Skalea) (fork of [`ConradZn/Skalea`](https://github.com/ConradZn/Skalea)) — Native System Settings 5-tile Retina HiDPI scaling patch (`fix/five-tile-qhd-fhd`)
- [Radeonized](https://github.com/Ce1lo/Radeonized) — AMD Radeon 660M Metal 3 driver stack with Legion 5 `82RD` board profile (`feat/legion-82rd`)
- [LegionToolkit-macOS](https://github.com/Ce1lo/LegionToolkit-macOS) — Universal macOS menu bar & dashboard utility for Lenovo Legion laptops
- [S0ixSleep](https://github.com/Ce1lo/S0ixSleep) (`io.github.vikenzo196.S0ixSleep`) — Modern Standby on AMD Rembrandt (`d3`, `l12`, CC6, `amd_pmc` SMU `OS_HINT`)
- `AMDZenPM` (`com.dinovn.AMDZenPM`) — Zen 3+ EPP/Boost power management
- `SimpleHDA` (`cn.laobamac.SimpleHDA`) — macOS Tahoe audio support
- `VoodooI2C` / `VoodooI2CHID` — Precision touchpad support
- `IntelBluetoothFirmware` / `BlueToolFixup` — Intel AX210 Bluetooth
- `USBToolBox` — Custom USB mapping
