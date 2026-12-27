# Lenovo Legion 5 15ARH7H (82RD) — macOS Tahoe OpenCore EFI

Sanitized OpenCore EFI, ACPI sources, and post-install helpers for running **macOS Tahoe 26.7.4 (`25G429`)** on the **Lenovo Legion 5 15ARH7H (`82RD`)** with **dGPU-only mode (RTX 3060 Laptop)** via **NVDriver**.

> **Warning:** All personal identifiers (`MLB`, `ROM`, `SystemSerialNumber`, `SystemUUID`, and Bluetooth controller info) have been replaced with placeholders in `EFI/OC/config.plist`. **Generate your own SMBIOS values before booting or signing in to Apple services.**

## Hardware Specifications

| Component | Details |
|---|---|
| Model | Lenovo Legion 5 15ARH7H (`82RD`), BIOS InsydeH2O `JUCN68WW` |
| CPU | AMD Ryzen 5 6600H (6C/12T Rembrandt) |
| iGPU | AMD Radeon 660M (`1002:1681`, `PciRoot(0x1)/Pci(0x8,0x1)/Pci(0x0,0x0)`) — **Disabled** |
| dGPU | NVIDIA GeForce RTX 3060 Laptop 6GB (`10de:2560`) — **Active via `NVDriver`** |
| Display | BOE 15.6" `2560×1440 @165Hz` (internal eDP, HiDPI scaled supported) |
| Memory | 16 GB DDR5 |
| Audio | Realtek ALC257 (`alcid=18`, `alcverbs=1`, `AppleALC` + `SimpleHDA`) |
| Wi-Fi / BT | Intel AX210 (`ForbiddenItlwm` + `IntelBluetoothFirmware` + `BlueToolFixup` + `BTLEAdvFixup`) |
| Ethernet | Realtek RTL8111 (`RealtekRTL8111.kext`) |
| SMBIOS | `MacBookPro16,1` |

## What Works & Known Caveats

- **Working:**
  - RTX 3060 Metal acceleration via `NVDriver` (`NVRMOpen.kext` + `NVGeForce.kext` in `/Library/Extensions/` + AuxKC)
  - Modern Standby (`S0ixSleep`) sleep/wake on **AC and Battery** (`wait=2`, `amd_cstate=1`, `safety=0`, `ec_wake=15,32`), with power-mode LED turning off and wake via power button (`_Q32`) or lid open (`_Q15`)
  - Intel AX210 Wi-Fi (with `ForbiddenItlwm`) & USB Bluetooth
  - Realtek ALC257 speakers & 3.5mm combo jack (auto-recovered after S0ix wake via `alc257-jackfix.sh`)
  - Legion Custom Mode (`0xFF`) & power/fan telemetry via `ReYogaSMC`
  - Internal `2560×1440` panel up to `165Hz` + HiDPI scaling
  - Clean `ExpressCard.menu` suppression via `pci-supports-link-change` on `PciRoot(0x1)/Pci(0x1,0x1)/Pci(0x0,0x0)`
- **Caveats / Notes:**
  - S0ix Modern Standby on Rembrandt draws ~`4.2 W` SoC package power (~`6–7 W` total system estimate). **Do not use `debug.s0ix.amd_cstate=2`** (causes wake hangs on this firmware).
  - External monitor hotplug while running can trigger `WindowServer` issues in `NVDriver`; connect before boot or check upstream `NVDriver` fixes.
  - Because `PCI0._UID` is `1` on this laptop, `DeviceProperties` paths use **`PciRoot(0x1)/...`**, NOT `PciRoot(0x0)/...`.
  - Keep Windows' separate EFI partition untouched when dual-booting.

## Before Booting (Required)

1. **Generate unique SMBIOS values** using [GenSMBIOS](https://github.com/corpnewt/GenSMBIOS) for `MacBookPro16,1` and replace these placeholders in `EFI/OC/config.plist` → `PlatformInfo` → `Generic`:
   - `MLB` (`M0000000000000001`)
   - `ROM` (`112233445566`)
   - `SystemSerialNumber` (`C02XXXXXXXXX`)
   - `SystemUUID` (`00000000-0000-0000-0000-000000000000`)
2. **BIOS settings:**
   - **Discrete Graphics** mode (or dGPU active)
   - Secure Boot: **Disabled**
   - Fast Boot: **Disabled**
   - Modern Standby (Windows/default `JUCN68WW`) — do NOT force S3 sleep unless testing independently
3. **dGPU driver (`NVDriver`):**
   - `NVRMOpen.kext` and `NVGeForce.kext` are installed to `/Library/Extensions/` and linked into `/Library/KernelCollections/AuxiliaryKernelExtensions.kc` (AuxKC), NOT injected from `EFI/OC/Kexts/`.
   - Ensure `NVRMOpen` sends `kIOFBNotifyDidPowerOff` / `kIOFBNotifyWillPowerOn` for fast pre-sleep transitions (~15–25s total instead of ~120s).

## Repository Contents

- `EFI/` — Sanitized OpenCore EFI folder (with `PciRoot(0x1)` iGPU masking and `pci-supports-link-change` on `GPP0/PEGP`)
- `ACPI-Source/` — Readable `.dsl` sources (`SSDT-S0IX-LEGION.dsl`, `SSDT-GPRW.dsl`, `SSDT-S3.dsl`)
- `Scripts/`:
  - `s0ix-arm.sh` & `com.local.s0ixsleep.plist` — Auto-arms `S0ixSleep` on boot (`wait=2`, `amd_cstate=1`, `safety=0`, `ec_wake=15,32`, `enable=1`)
  - `alc257-jackfix.sh` & `com.local.alc257jackfix.plist` — Restores Realtek ALC257 CTIA headset codec verbs after S0ix wake
  - `legion_bt_reset.c` — Optional `USBDeviceReEnumerate` recovery helper for Intel AX210 Bluetooth (`0x8087:0x0032`)

## Post-Install Daemons

Install the `S0ixSleep` auto-arm daemon:

```bash
sudo install -o root -g wheel -m 755 Scripts/s0ix-arm.sh /usr/local/bin/s0ix-arm.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.s0ixsleep.plist /Library/LaunchDaemons/com.local.s0ixsleep.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.s0ixsleep.plist
```

Install the `ALC257` 3.5mm headset auto-recovery daemon:

```bash
sudo install -o root -g wheel -m 755 Scripts/alc257-jackfix.sh /usr/local/bin/alc257-jackfix.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.alc257jackfix.plist /Library/LaunchDaemons/com.local.alc257jackfix.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.alc257jackfix.plist
```

## Credits

- [OpenCorePkg](https://github.com/acidanthera/OpenCorePkg) & Acidanthera (`Lilu`, `VirtualSMC`, `AppleALC`, `RestrictEvents`, `BrightnessKeys`, `NVMeFix`, `BlueToolFixup`, `BrcmPatchRAM`)
- [NVDriver](https://github.com/lzhoang2801/NVDriver)
- [S0ixSleep](https://github.com/vikenzo196/S0ixSleep)
- [ReYogaSMC](https://github.com/zhen-zen/YogaSMC) / community forks
- [SimpleHDA](https://github.com/SimpleHDA), `ForbiddenItlwm`, `AMDZenPM`, `AMDZenSMC`, `VoodooI2C`, `USBToolBox`, `ForgedInvariant`, `ECEnabler`
