# Lenovo Legion 5 15ARH7H (82RD) — macOS Tahoe OpenCore EFI

<p align="center">
  <b>Ngôn ngữ / Language:</b> &nbsp; <a href="README.md">English</a> &nbsp;|&nbsp; <b>Tiếng Việt</b>
</p>

![macOS Tahoe 26.7.4](https://img.shields.io/badge/macOS-Tahoe%2026.7.4%20(25G429)-111827?logo=apple&logoColor=white)
![OpenCore](https://img.shields.io/badge/OpenCore-Bootloader-2563EB)
![GPU](https://img.shields.io/badge/RTX%203060%20Laptop-Metal%204%20(NVDriver)-76B900?logo=nvidia&logoColor=white)
![Backlight](https://img.shields.io/badge/PWM%20Backlight-nvkms%20Native-10B981)
![Sleep](https://img.shields.io/badge/Sleep-S0ix%20Modern%20Standby-6366F1)
![Wi-Fi](https://img.shields.io/badge/Intel%20AX210-Wi--Fi%20%2B%20AWDL-0071C5?logo=intel&logoColor=white)
![GitHub Stars](https://img.shields.io/github/stars/Ce1lo/Lenovo-Legion-5-15ARH7H-Hackintosh?style=flat&color=f59e0b)

Bộ OpenCore EFI đã được làm sạch thông tin cá nhân, kèm mã nguồn ACPI hotpatch (`.dsl`) và các daemon sau cài đặt để chạy **macOS Tahoe 26.7.4 (`25G429`)** trên **Lenovo Legion 5 15ARH7H (`82RD`)** ở chế độ **chỉ dùng dGPU (RTX 3060 Laptop 6GB)** với **NVDriver**.

> **Cảnh báo:** Toàn bộ thông tin định danh cá nhân (`MLB`, `ROM`, `SystemSerialNumber`, `SystemUUID`, và `bluetoothInternalControllerInfo`) đã được xóa sạch và thay bằng giá trị mẫu trong `EFI/OC/config.plist`. **Hãy tự tạo bộ SMBIOS riêng trước khi boot hoặc đăng nhập dịch vụ Apple.**

---

## Ảnh chụp thực tế

Ảnh chụp màn hình macOS thật từ chính chiếc Lenovo Legion 5 15ARH7H này (đã che tên cá nhân, avatar Apple Account và Serial Number):

| System Information — RTX 3060 Metal 4 & 165Hz HiDPI | System Settings — Độ sáng native & 165Hz |
| :---: | :---: |
| ![System Information Metal 4](docs/system-info-metal4.png) | ![Displays Native Brightness](docs/displays-brightness.png) |

| About This Mac — Ryzen 5 6600H & Tahoe 26.7.4 | App đi kèm — [LegionToolkit-macOS](https://github.com/Ce1lo/LegionToolkit-macOS) |
| :---: | :---: |
| ![About This Mac](docs/about-this-mac.png) | ![Legion Toolkit Menu Bar](docs/legion-toolkit-menubar.png) |

| Bảng điều khiển Legion Toolkit — HiDPI & `165 Hz` |
| :---: |
| ![Legion Toolkit Dashboard](docs/legion-toolkit-dashboard.png) |

---

## Điểm nổi bật

- **RTX 3060 Laptop 6GB — Tăng tốc Metal 4 đầy đủ + Giải mã phần cứng AV1** thông qua [`Ce1lo/NVDriver`](https://github.com/Ce1lo/NVDriver/tree/mega/9e3601a-all-prs) (`mega/9e3601a-all-prs` `0dd9ca4`: upstream `master 9e3601a` PR `#97–#100` gồm AV1 `NVVideoDecodeMask=11` + PR `#87–#91`, `#80`, `#101`, `NVRMOpen.kext` + `NVGeForce.kext` trong AuxKC, âm thanh HDMI/DP gốc qua `NVHDADevice`, **`130 W` TGP** qua `nvrmtgp=1`, **`0.085s` / `140.79 iter/s`** Metal FMA x12 — `+78.7%` so với mức `80 W`, 0 lỗi crash `WindowServer`, kèm bản vá tránh tràn `vc_tabs` khi handback `2560×1440` lúc shutdown trong `NVDisplayAttributes.cpp`).
- **Menu scale 5 ô Retina HiDPI gốc trong System Settings** thông qua [`Ce1lo/Skalea`](https://github.com/Ce1lo/Skalea/tree/fix/five-tile-qhd-fhd) (`fix/five-tile-qhd-fhd` `d95ec0b`, fork từ `ConradZn/Skalea`, issue [`ConradZn/Skalea#7`](https://github.com/ConradZn/Skalea/issues/7)): vá `MonitorPanel.framework` `-[MPDisplay determineTrimmedModeList]` (`+0x60f: 0x03 → 0x02` và NOP tại `+0x7a5`) để giữ `_hqModesForChiclets` trên cả màn `2560×1440` QHD và `1920×1080` (`isHiDPI=1`, `hqChic=1`, `def=1920x1080`, thay thế override `DisplayProductID-a2d` `3840×2160` cũ).
- **NVK Vulkan `1.4.368` + OpenGL 4.6 Zink (ABI v2) với Async Present Ring:**
  - Thay thế cơ chế cấp phát/đồng bộ mỗi frame trong `nvk_darwin_wsi.mm` & `nvk_zink_frontend.c` bằng `PresentRing` bất đồng bộ 2 slot, cache userptr `IOSurfaceID` có `CFRetain`, `nvk_wsi_drain_zink` khi thu hồi swapchain (xóa lỗi `Xid 31 FAULT_PTE` khi chuyển fullscreen↔borderless), và deferred fence ring 2 slot.
  - Đã test thực tế trên **Minecraft `26.4.1` NeoForge (`ChillCraft` 70+ mod + `Sodium 0.9.4 + Iris 1.12.5 + DistantHorizons`)** qua OpenGL 4.6 Zink (`mesa_glthread=true`, `MESA_NO_ERROR=true`, `-Xmx6144M`): 0 crash / 0 Xid, `~60 FPS` với shader ComplementaryUnbound Medium, `~120+ FPS` không shader.
  - *(Lưu ý: 2 lỗi upstream ghi nhận khi test — `nvair2nir` thiếu `air.write_texture_2d.device_coherent.v4f32` qua MoltenVK, và `Xid 13 Misaligned Address @ 0xc81ab60` trên MC `26.4.1` RenderPearl native Vulkan.)*
- **Chuyển đổi 2 chế độ GPU (`RTX 3060` ↔ `Radeon 660M` Hybrid):**
  - **Radeon 660M (`Metal 3`)** qua [`Ce1lo/Radeonized`](https://github.com/Ce1lo/Radeonized/tree/feat/legion-82rd) (`feat/legion-82rd` `0e34bb2`: `v2.0.2` + sửa nhịp scheduler gốc `165 Hz` `6065 µs`, thêm board profile riêng `82RD` `1002:1681` / `17aa:3afe` bật mặc định HiDPI/display-sleep/EDID, `RBFBModeCount=8` `165–48 Hz`, `1 GB UMA` hết lỗi phân mảnh `33.75 MB`, đạt `10/10` test `82RD` mới).
  - **[`Ce1lo/LegionDGPUOff`](https://github.com/Ce1lo/LegionDGPUOff)** (`1.0.0`): tắt nguồn RTX 3060 (`01:00.0`) về Optimus `D3cold` (`VID 0xFFFF`, `GSTA 0`) *chỉ* khi có `-nvrmoff` — giảm ăn pin từ **`-59.25 W` → `-42.84 W` (`660M`) → `-21.76 W` (`660M` + `LegionDGPUOff`, `49.4°C`, giảm `-37.49 W` / `-63.3%`)**.
- **Chuyển mode 1 chạm & HUD Project Mode kiểu Win+P (`⌃⌥P`)** trong [`Ce1lo/LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) (`3a97d04`):
  - Chuyển đổi Dual-GPU (`scripts/legion-gpu-mode.sh`) tự động đồng bộ `config.plist`, `DeviceProperties`, `RembrandtGPU.kext`, `LegionDGPUOff.kext`, `boot-args`, và `d3=` trong `s0ix-arm.sh`, thêm mục telemetry **Radeon 660M (`Radeonized`)** + trạng thái `LegionDGPUOff` (`scripts/legion-660m-verify.sh`, `8d79470`), và tách riêng kiểm tra sysctl `debug.nvrm.d3_mode` / `boost_mode` (`3a97d04`).
  - **HUD Project Mode kiểu Windows `Win+P` (`⌃⌥P`)** kèm hotkey điều hướng Carbon tạm thời (`↑/↓/Tab/Enter/Space/Esc`), 4 chế độ (**Chỉ màn laptop / Nhân đôi / Mở rộng / Chỉ màn rời**), ngắt kết nối hẳn màn trong (`CGSConfigureDisplayEnabled(false)` + `dsyp=0` cắt buffer HiDPI `3840×2160` và khóa chuột), tự nối lại khi rút màn rời, chặn chế độ `.pcOnly` tắt màn rời cuối cùng khi không thấy màn laptop (`3a97d04`), và lưu vĩnh viễn vị trí `(x, y)` + màn chính theo `vendor-model-serial`.
  - Giãn chu kỳ polling telemetry (`2s → 4s` AC, `8s` pin) giảm CPU app **`15.2% → 1.2–4.1%`**, kèm lưu ý ghim lại `CDHash` cho `FanAuthorization` khi chỉnh quạt custom (`4600 RPM`).
- **Chỉnh độ sáng phần cứng PWM gốc trên RTX 3060 (`AppleBacklightDisplay` + phím cứng `F5`/`F6` hoạt động)** thông qua [`ACPI-Source/SSDT-NBCI-BL.dsl`](ACPI-Source/SSDT-NBCI-BL.dsl):
  - Khắc phục lỗi `NBCI` `Arg2 == 0x14` (`GETBACKLIGHT`) của Lenovo trả về `Package (0x20)` kèm phần tử thừa chưa khởi tạo bằng cách trả về `Package (0x07)` gọn chuẩn (chỉ áp dụng cho Darwin).
  - Định tuyến truy vấn độ sáng EC `_Q11`/`_Q12` → `\_SB.PCI0.GPP0.PEGP.EDP0` (`0x87`/`0x86`) + `VPC0` (`0x80`).
  - Đổi tên có chọn lọc `\OSTP` → `\XOST` để đặt `\TPOS = 0x70` và `EC0.OSTY = 0x06` (chế độ OS Win10/11) chỉ trên Darwin — giữ nguyên `OSTB`/`HPET._STA`, `_OSI` toàn cục, S0ix và Windows — giúp EC của Lenovo phát `_Q11`/`_Q12` khi bấm **phím cứng `F5`/`F6`** (đã kiểm chứng thực tế: `BrightnessPanel = EDP0`, HUD độ sáng macOS gốc mượt mà).
- **Modern Standby (`S0ixSleep`) hoạt động ổn định** trên cả **sạc AC và pin** ([`Ce1lo/S0ixSleep`](https://github.com/Ce1lo/S0ixSleep/tree/feat/amd-rembrandt-s0ix) `31488b8`: `wait=2`, `amd_cstate=2` CC6 `core_mw = 0 mW`, `period=250`, `dark_quiet=1`, `d3=35:00.0,03:00.0`, `l12=00:01.2,00:02.4,00:02.2`, `amd_pmc=1` SMU `69.63.79` `OS_HINT`, `safety=0`, `ec_wake=15,32`), tắt đèn nút nguồn đúng cách và wake sạch bằng nút nguồn (`_Q32`) hoặc mở nắp (`_Q15`).
- **Optimus `D3cold` phần cứng thật khi ngủ (`nvrmd3=cold`)** qua [`Ce1lo/NVDriver`](https://github.com/Ce1lo/NVDriver/tree/feat/nvrmd3-s0ix-sleep) (`38dc965`) — cắt nguồn RTX 3060 khi S0ix (`~27.8 W` / `43.4%/h` → `~6.5 W` / `~10%/h`, tiết kiệm **`~21 W`**) và mở 2 runtime sysctl không cần `sudo`: `debug.nvrm.boost_mode` (`0`=Eco, `1`=Always, `2`=Apps) và `debug.nvrm.d3_mode` (`0`=Off, `1`=D3hot, `2`=D3cold).
- **Tản nhiệt CPU & quản lý điện năng Zen 3+** qua `AMDZenPM.kext` đã tinh chỉnh (`EPP = 200`, `GovernorPeriodMs = 20`, `UtilHeadroomPct = 112`, `UpThreshold = 85`, `DownThreshold = 25`, `IdleThresholdUs = 30`) + công cụ userspace [`Scripts/zenpm_ctl.c`](Scripts/zenpm_ctl.c) (`CC6` ~`78.5–84.5%`, điện năng package giảm `39.6 W → 26.1–33.0 W`).
- **Fix bàn phím RGB 4 vùng** qua `ITE8295Interface1Block.kext` (chặn `IOUSBHostInterface@1` trên `048d:c975`, xóa sạch lỗi `0xe00002ed` để ReportID `0xCC` hoạt động trong `LegionToolkit-macOS`).
- **Ẩn vĩnh viễn icon `ExpressCard.menu` giả trên thanh Menu Bar** qua patch `IOPCIFamily` `IOPCIIsHotplugPort` cho macOS Tahoe (`0x21 → 0x00`), chặn cờ `IOPCIHotPlug`/`IOPCIEjectable` sai trên AMD Root Port (`GPP0@1,1` và `GP11@3,1`).
- **Logo boot sạch, hết hẳn nháy đỏ & Full BAR1** qua `ResizeAppleGpuBars = 8` + `nvrmbar1=max` (`NVBar1Length = 8 GB`, `NVBar1StaticBytes = 5.71 GB`, `NVBar1WcRingCap = 5.67 GB`) và pre-clear framebuffer trong `NVDisplayHeadEngine` (`Ce1lo/NVDriver` `legion/mega-5ad475b-20261230`).
- **Vulkan 1.4 (`nvkmd_darwin`) + OpenGL 4.6 (Zink/CGL)** & userspace `-march=znver3` (`NVMTLDriver` / `NVAir2Nak` / `NVVADriver`, WindowServer CBC compression, adaptive GPU P-state boost `nvrmboost=apps` / `nvrmboost_thresh=8`).
- **Wi-Fi Intel AX210, AWDL / AirDrop & Bluetooth** qua [`Ce1lo/ForbiddenItlwm`](https://github.com/Ce1lo/ForbiddenItlwm) (`v0.8.0` + PR `#196` `DVACT_WAKEUP` retry) + `BTLEAdvFixup` (`v0.9.15` + PR `#212` sửa lỗi `SIGBUS` bằng process-private COW + `-btleadvlemouse`) + `IntelBluetoothFirmware` + `BlueToolFixup` + daemon tự phục hồi [`Scripts/ax210-bt-watch.sh`](Scripts/ax210-bt-watch.sh) v2 (tự xử lý cả kẹt BT sau S0ix wake lẫn crash-loop `bluetoothd` lúc runtime / `FoundBluetoothInterfaces() returned false` qua [`Scripts/legion_bt_reset.c`](Scripts/legion_bt_reset.c), timeout 6s & cooldown 90s).
- **LAN Ethernet Realtek RTL8111 (`v3.0.2`)**.
- **Cảm biến Lenovo EC/WMI & Custom Mode (`0xFF`)** qua [`Ce1lo/ReYogaSMC`](https://github.com/Ce1lo/ReYogaSMC) (`IdeaVPC`) và ứng dụng macOS Universal [`Ce1lo/LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS).
- **Âm thanh Realtek ALC257** (`alcid=18`, `alcverbs=1`, `AppleALC` + `SimpleHDA`) kèm tự động khôi phục cổng tai nghe 3.5mm CTIA sau khi wake từ S0ix ([`Scripts/alc257-jackfix.sh`](Scripts/alc257-jackfix.sh)).

---

## Cấu hình phần cứng

| Thành phần | Chi tiết |
|---|---|
| **Mẫu máy** | Lenovo Legion 5 15ARH7H (`82RD`), BIOS InsydeH2O `JUCN68WW` |
| **CPU** | AMD Ryzen 5 6600H (6C/12T Rembrandt, Zen 3+) |
| **iGPU** | AMD Radeon 660M (`1002:1681`, `PciRoot(0x1)/Pci(0x8,0x1)/Pci(0x0,0x0)`) — **Đã tắt** (`-rbgpuoff`) |
| **dGPU** | NVIDIA GeForce RTX 3060 Laptop 6GB (`10de:2560`) — **Hoạt động qua `NVDriver` (Metal 4)** |
| **Màn hình** | BOE 15.6" `NE156QHM-NY4` `2560×1440 @165Hz` (eDP, hỗ trợ HiDPI scale, đèn nền PWM `nvkms`) |
| **RAM** | 16 GB DDR5 |
| **Âm thanh** | Realtek ALC257 (`alcid=18`, `alcverbs=1`, `AppleALC` + `SimpleHDA`) |
| **Wi-Fi / BT** | Intel AX210 (`ForbiddenItlwm` + `IntelBluetoothFirmware` + `BlueToolFixup` + `BTLEAdvFixup`) |
| **Ethernet** | Realtek RTL8111 (`RealtekRTL8111.kext`) |
| **Bàn phím** | USB HID `ITE Device(8910)` (`048d:c102`) |
| **SMBIOS** | `MacBookPro16,1` |

---

## Tính năng hoạt động & Lưu ý

### Đã hoạt động tốt
- Tăng tốc đồ họa Metal 4 + giải mã AV1 trên RTX 3060 Laptop 6GB (`NVDriver` [`mega/9e3601a-all-prs`](https://github.com/Ce1lo/NVDriver/tree/mega/9e3601a-all-prs) `0dd9ca4`: upstream `master 9e3601a` PR `#97–#100` gồm AV1 `NVVideoDecodeMask=11` + PR `#87–#91`, `#80`, `#101`, fix `vc_tabs` khi shutdown, Optimus `D3cold` tiết kiệm ~`21 W` khi sleep, runtime sysctl `debug.nvrm.boost_mode`/`d3_mode`, ABI v2, userspace `-march=znver3`, WindowServer CBC VRAM compression, adaptive GPU boost `nvrmboost=apps`, fix nháy đỏ boot, kèm NVK Vulkan `1.4.368` async ring + OpenGL 4.6 Zink tại `/Library/Application Support/NVK.bundle`)
- Menu scale 5 ô Retina HiDPI gốc trong System Settings → Displays ([`Ce1lo/Skalea`](https://github.com/Ce1lo/Skalea/tree/fix/five-tile-qhd-fhd) `d95ec0b`, issue [`ConradZn/Skalea#7`](https://github.com/ConradZn/Skalea/issues/7))
- Bàn phím RGB 4 vùng (`ITE8295Interface1Block.kext` mở khóa ReportID `0xCC`, 0 lỗi `0xe00002ed`)
- Smart LoDPI↔HiDPI qua [`LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) (`bootLoDPIThenHiDPI` + `batteryLoDPISaver` tùy chọn)
- Không còn icon `ExpressCard.menu` ("Power off Card") giả trên Menu Bar (patch Tahoe `IOPCIIsHotplugPort`, đã verify `ExpressCard NOT loaded!`)
- Thanh trượt độ sáng PWM phần cứng gốc của RTX 3060 **và phím cứng `F5`/`F6`** (`AppleBacklightDisplay`, `BrightnessPanel = EDP0`, `OSTP -> XOST` `TPOS=0x70` / `EC0.OSTY=0x06`, `_Q11`/`_Q12` → `PEGP.EDP0`)
- Màn hình trong `2560×1440` ở `165Hz` + HiDPI scale (kể cả `1920×1080 HiDPI @ 165Hz` qua override `3840×2160`)
- Modern Standby (`S0ixSleep`) sleep/wake trên cả sạc AC và pin (`amd_cstate=2` CC6 `core_mw = 0 mW`, `period=250`, `d3=35:00.0,03:00.0`, `l12=3/3` link PCIe, `amd_pmc=1` SMU `69.63.79` `OS_HINT`, ~`3.65 W` SoC package)
- Tản nhiệt CPU & tùy chỉnh Boost/EPP (`AMDZenPM` + `zenpm_ctl.c`)
- Wi-Fi Intel AX210 (`ForbiddenItlwm` `v0.8.0` + PR `#196` `DVACT_WAKEUP` retry + AWDL theo nhu cầu + `AirPodsMode` từ PR `#178`) & Bluetooth (`BTLEAdvFixup` `v0.9.15` + PR `#212` COW + `-btleadvlemouse`)
- Loa ngoài & cổng combo 3.5mm Realtek ALC257 (tự khôi phục sau khi wake từ S0ix)
- LAN Ethernet Realtek RTL8111 (`v3.0.2`)
- Cảm biến Lenovo EC/WMI, Conservation Mode (giữ pin), FnLock, Custom Mode (`0xFF`) và giới hạn CPU/GPU qua `ReYogaSMC` `v2.2.4` ([`feat/legion-cpu-limit-writes`](https://github.com/Ce1lo/ReYogaSMC/tree/feat/legion-cpu-limit-writes), khớp PCI `17aa:3afe` `pci_matched`; [PR `#28`](https://github.com/hoaug-tran/ReYogaSMC/pull/28) đã merge, [PR `#30`](https://github.com/hoaug-tran/ReYogaSMC/pull/30) ghi CPU limits theo profile **đã merge** `99429f0` kèm 5/5 bài test phần cứng `82RD`) và app [`LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) (`3a97d04`: HUD Project Mode `⌃⌥P` kiểu Win+P kèm lưu vị trí màn, ngắt màn trong & chặn `.pcOnly` tắt màn rời cuối cùng, mục telemetry Radeon 660M (`Radeonized`), tách riêng kiểm tra sysctl `d3_mode`/`boost_mode`, giãn polling giảm CPU `15.2% → 1.2–4.1%`, tab **NVIDIA** telemetry/điều khiển trực tiếp, **Auto-Eco khi dùng pin** 60Hz HiDPI + GPU Eco, sửa deadlock tab Lighting, MenuBar 2 tầng có icon & màu + Popover SwiftUI, hook `Fn+Q` Custom `0xFF` + popup màu, AMDZenPM Sub-Profiles, HiDPI/Hz/Overdrive, ScrollFlip hybrid và Caffeinate)

### Lưu ý / Hạn chế đã biết
- **Điện năng khi S0ix:** Modern Standby trên Rembrandt với `D3cold` + `amd_cstate=2` + `d3` + `3× l12` + `amd_pmc=1` hạ `core_mw` xuống **`0 mW`** và công suất package SoC xuống ~**`3.65 W`** (tổng mức hao pin còn ~`6.5 W` so với `~27.8 W` trước khi có `nvrmd3=cold`). Phần điện năng uncore còn lại chủ yếu do USB hub/dongle ngoài và các khối FCH chưa gate.
- **Xuất màn rời ở chế độ `660M`:** Trên Legion 5 `82RD`, HDMI và toàn bộ cổng USB-C DisplayPort đều nối cứng vào RTX 3060, nên khi boot riêng `660M` chỉ xuất được màn trong eDP.
- **An toàn console khi Shutdown:** Giữ `UEFI.Output.Resolution = "Max"` (`ForceResolution = False`) và bỏ `-v` khỏi `boot-args` kèm `NVDriver` `0dd9ca4` để tránh panic `vc_tabs` / `vcputc_options` khi `IONVMeFamily` in log lúc tắt máy.
- **Cắm nóng màn hình ngoài:** Đã tích hợp bản vá topology rút HDMI (`#68`, [`fix/hdmi-unplug-topology`](https://github.com/Ce1lo/NVDriver/tree/fix/hdmi-unplug-topology)) vào `legion/mega-7936f1f-metal4-rt-av1` để test thực tế sau reboot.
- **Icon `ExpressCard.menu` trên thanh Menu Bar (ĐÃ SỬA GỐC):** Đã xử lý triệt để ở kernel bằng patch `Kernel -> Patch` `Legion5 | IOPCIIsHotplugPort | Suppress false ExpressCard hotplug on AMD Root Ports | 26.0+` (`83e04041bc21000000 → 83e04041bc00000000` trên `com.apple.iokit.IOPCIFamily`, Tahoe `25.0.0–25.99.99`).
- **Tăng tốc GPU cho app Chromium / Electron:** Cần có `ANGLE_FEATURE_OVERRIDES_DISABLED=disableMetalOnNvidia` trước khi app mở (`com.lzhoang2801.nvdriver.angle.plist` + `~/.zshrc`). Nếu macOS tự mở lại app quá sớm lúc login và rớt về `--use-gl=disabled`, chỉ cần thoát hẳn (`Cmd+Q`) rồi mở lại 1 lần là bật Metal GPU (~giảm ~9× CPU cho `gpu-process`).

---

## Đo đạc hiệu năng (Trước & Sau tối ưu)

Số liệu thực tế đo trên Lenovo Legion 5 15ARH7H (`macOS Tahoe 26.7.4 / 25G429`, `1728×972 @165Hz HiDPI`, backing `3456×1944`):

| Hạng mục | Phase 0 Baseline | Sau tối ưu (Đã verify) |
|---|---|---|
| **Antigravity `gpu-process`** | `--use-gl=disabled` (`91–100%` CPU) | Metal GPU (`10.4%` CPU TB, `86 MB` RSS — **nhẹ hơn ~9×**) |
| **CPU `CC6` Residency (`EPP=32`)** | `68.8%` | `78.5%` TB (đỉnh `83.4%`) |
| **Công suất CPU Package (`EPP=32`)** | `39.6 W` | `33.0 W` TB (`-16.7%`, thấp nhất `29.0 W`) |
| **Metal `3456×1944` HiDPI Render** | *(chưa đo)* | **`513.8 FPS`** (`1.946 ms/frame`, 200 frame, 0 reset) |
| **MPS GEMM `2048×2048` (FP16 / FP32)** | `144.9 ms` / `109.0 ms` | Tốt nhất **`135.6 ms` / `100.2 ms`** *(median `141.7 / 111.6 ms` khi desktop chạy; Phase 3 idle `131.3 / 91.6 ms`)* |
| **Vulkan 1.4 (`nvkmd_darwin`)** | Chưa cài | **PASS** (`0.42s`, 7/7 suite, 1500 GPFIFO chain, 0 deadlock) |
| **OpenGL 4.6 (`Zink` / `NVK`)** | Chưa cài | **PASS** (`0.86s`, `GL 4.6 / GLSL 4.60`, `RGBA=(51,153,204,255)`) |
| **RGB 4 vùng (`048d:c975`)** | Lỗi `0xe00002ed` | **`0` lỗi** (`ITE8295Interface1Block.kext`, ReportID `0xCC`) |
| **Icon `ExpressCard.menu`** | Hiện "Power off Card" | **Ẩn vĩnh viễn** (`IOPCIIsHotplugPort`, `NOT loaded`) |
| **GPU `nvrmtgp=1` Metal FMA x12** | `0.152s` (`78.77 iter/s`, `80 W`, `apps`) | **`0.085s` (`140.79 iter/s`, `130 W`, `mega/9e3601a-all-prs` — `+78.7%`)** |
| **Minecraft `26.4.1` Zink (GL 4.6)** | Sync present (`2.76–5.95 ms` swap) | **Async `PresentRing`** (`~60 FPS` shader Medium, `~120+ FPS` không shader, 0 Xid) |
| **CPU `LegionToolkit.app` lúc nghỉ** | `15.2%` (polling AC `2s`) | **`1.2–4.1%`** (polling AC `4s` / pin `8s`) |
| **CPU `12T` (`cpu_bench.py`)** | `2.279s` (`2.66 GHz`, `25 W`, `EPP=200`) | **`0.658s` (`4.10 GHz`, `50.9 W`, `EPP=0` — `3.46×`)** |
| **Hao pin khi dùng nhẹ (rút sạc)** | `-59.25 W` (`RTX 3060`, `165Hz`, `69.1°C`) | **`-21.76 W` (`660M` + `LegionDGPUOff`, `60Hz`, `49.4°C` — `-63.3%`)** |
| **Hao pin khi ngủ S0ix** | `~27.8 W` (`43.4%/h`, chưa có `nvrmd3`) | **`~6.5 W`** (`~10%/h`, Optimus `D3cold` — **tiết kiệm `~21 W`**) |
| **S0ix `core_mw` / `pkg_mw` / `l12`** | `79 mW` / `4256 mW` / `0/3` | **`0 mW`** (`amd_cstate=2` CC6) / **`3661 mW`** (`amd_pmc=1`) / **`3/3` link** |
| **Nháy đỏ boot / GPU Reset** | Nháy đỏ khi boot | **0 nháy đỏ**, `NVChannelResetGen = 0` |
- **Đường dẫn ACPI Root:** Do `PCI0._UID` trên máy này là `1`, mọi đường dẫn trong `DeviceProperties` phải dùng **`PciRoot(0x1)/...`**, **không** phải `PciRoot(0x0)/...`.
- **An toàn Dual-boot:** Giữ nguyên phân vùng EFI riêng của Windows (`SYSTEM_DRV`), không chỉnh sửa.

---

## Cần làm trước khi boot (Bắt buộc)

1. **Tạo bộ SMBIOS riêng** bằng [GenSMBIOS](https://github.com/corpnewt/GenSMBIOS) cho `MacBookPro16,1` và thay thế các giá trị mẫu trong `EFI/OC/config.plist` → `PlatformInfo` → `Generic`:
   - `MLB`: `M0000000000000001`
   - `ROM`: `112233445566`
   - `SystemSerialNumber`: `C02XXXXXXXXX`
   - `SystemUUID`: `00000000-0000-0000-0000-000000000000`
2. **Thiết lập BIOS (`JUCN68WW`):**
   - Chế độ đồ họa: **Discrete Graphics** (bật dGPU)
   - Secure Boot: **Disabled**
   - Fast Boot: **Disabled**
   - Giữ mặc định Modern Standby (không ép S3 trừ khi bạn tự test riêng)
3. **Driver dGPU (`NVDriver`):**
   - `NVRMOpen.kext` và `NVGeForce.kext` được cài vào `/Library/Extensions/` và liên kết vào `/Library/KernelCollections/AuxiliaryKernelExtensions.kc` (AuxKC), **không** inject từ `EFI/OC/Kexts/`.
   - Nên dùng nhánh/bản build có `kIOFBNotifyDidPowerOff` / `kIOFBNotifyWillPowerOn` để thời gian vào sleep nhanh (~15–25 giây).

---

## Cấu trúc kho lưu trữ

```text
.
├── EFI/                              # Thư mục OpenCore EFI đã làm sạch thông tin
│   └── OC/
│       ├── ACPI/                     # Các file SSDT đã biên dịch (gồm SSDT-NBCI-BL.aml)
│       ├── Kexts/                    # Các kext đi kèm (AMDZenPM đã tinh chỉnh, ITE8295Interface1Block.kext)
│       └── config.plist              # Config đã làm sạch (PciRoot(0x1), ACPI patches)
├── ACPI-Source/                      # Mã nguồn ASL dễ đọc (.dsl)
│   ├── SSDT-GPRW.dsl                 # Chặn các GPE gây tự wake ngay lập tức
│   ├── SSDT-NBCI-BL.dsl              # Đèn nền PWM NBCI RTX 3060 + _Q11/_Q12 + OSTP/OSTY
│   ├── SSDT-S0IX-LEGION.dsl          # Modern Standby PEP _DSM (chỉ trên Darwin)
│   └── SSDT-S3.dsl                   # Helper hỗ trợ sleep
├── Scripts/                          # Daemon & công cụ CLI sau cài đặt
│   ├── s0ix-arm.sh                   # Tự động kích hoạt S0ixSleep khi khởi động
│   ├── com.local.s0ixsleep.plist     # LaunchDaemon cho s0ix-arm.sh
│   ├── alc257-jackfix.sh             # Khôi phục verb tai nghe 3.5mm CTIA ALC257 sau khi wake
│   ├── com.local.alc257jackfix.plist # LaunchDaemon cho alc257-jackfix.sh
│   ├── ax210-bt-watch.sh             # Tự phục hồi BT AX210 (sau S0ix wake + crash-loop runtime)
│   ├── com.local.ax210btfix.plist    # LaunchDaemon cho ax210-bt-watch.sh
│   ├── legion-panel-power.c          # CLI ngắt/nối lại màn hình trong eDP
│   ├── zenpm_ctl.c                   # Công cụ CLI quyền root điều khiển Boost/EPP của AMDZenPM
│   └── legion_bt_reset.c             # Công cụ reset/re-enumerate USB Bluetooth Intel AX210
└── docs/                             # Ảnh chụp màn hình macOS thực tế (đã che PII)
    ├── system-info-metal4.png        # System Information (RTX 3060 6GB, Metal 4, 165Hz)
    ├── displays-brightness.png       # Thanh chỉnh độ sáng native & 165Hz
    ├── about-this-mac.png            # About This Mac (đã che Serial)
    └── legion-toolkit-menubar.png    # Popover thanh menu LegionToolkit
```

---

## Daemon & Công cụ sau cài đặt

### 1. Daemon tự kích hoạt `S0ixSleep`
```bash
sudo install -o root -g wheel -m 755 Scripts/s0ix-arm.sh /usr/local/bin/s0ix-arm.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.s0ixsleep.plist /Library/LaunchDaemons/com.local.s0ixsleep.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.s0ixsleep.plist
```

### 2. Daemon khôi phục jack tai nghe 3.5mm `ALC257` khi wake
```bash
sudo install -o root -g wheel -m 755 Scripts/alc257-jackfix.sh /usr/local/bin/alc257-jackfix.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.alc257jackfix.plist /Library/LaunchDaemons/com.local.alc257jackfix.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.alc257jackfix.plist
```

### 3. Công cụ điều chỉnh tản nhiệt trực tiếp `AMDZenPM` (`zenpm-ctl`)
```bash
clang -O2 Scripts/zenpm_ctl.c -framework IOKit -framework CoreFoundation -o zenpm-ctl
sudo install -o root -g wheel -m 755 zenpm-ctl /usr/local/bin/zenpm-ctl
```

### 4. Reset & daemon tự phục hồi Bluetooth Intel AX210 (`legion-bt-reset` + `ax210-bt-watch`)
```bash
clang -O2 Scripts/legion_bt_reset.c -framework IOKit -framework CoreFoundation -o legion-bt-reset
sudo install -o root -g wheel -m 755 legion-bt-reset /usr/local/bin/legion-bt-reset
sudo install -o root -g wheel -m 755 Scripts/ax210-bt-watch.sh /usr/local/bin/ax210-bt-watch.sh
sudo install -o root -g wheel -m 644 Scripts/com.local.ax210btfix.plist /Library/LaunchDaemons/com.local.ax210btfix.plist
sudo launchctl bootstrap system /Library/LaunchDaemons/com.local.ax210btfix.plist
```

### 5. Công cụ CLI ngắt/nối lại màn hình trong (`legion-panel-power`)
```bash
clang -O2 Scripts/legion-panel-power.c -framework IOKit -framework CoreFoundation -framework CoreGraphics -o legion-panel-power
sudo install -o root -g wheel -m 755 legion-panel-power /usr/local/bin/legion-panel-power
```

---

## Ủng hộ dự án

> Nếu bộ EFI, ACPI hotpatch hoặc số liệu benchmark này giúp bạn tiết kiệm thời gian debug trên Legion 5 `15ARH7H` (`82RD`), hãy tặng 1 ⭐ cho repo này và app đi kèm [`LegionToolkit-macOS`](https://github.com/Ce1lo/LegionToolkit-macOS) — giúp anh em Legion Hackintosh khác dễ tìm thấy và tiếp thêm động lực cập nhật lâu dài!

---

## Ghi công & Dự án nguồn

- [Acidanthera](https://github.com/acidanthera) — OpenCorePkg, Lilu, VirtualSMC, AppleALC, BrightnessKeys, RestrictEvents, NVMeFix
- [NVDriver](https://github.com/Ce1lo/NVDriver) (bản fork từ upstream `lzhoang2801` / GSP-RM macOS NVIDIA driver stack)
- [ForbiddenItlwm](https://github.com/Ce1lo/ForbiddenItlwm) (bản fork từ [`retropineaple/ForbiddenItlwm`](https://github.com/retropineaple/ForbiddenItlwm))
- [ReYogaSMC](https://github.com/Ce1lo/ReYogaSMC) — Lenovo EC/WMI kext & VirtualSMC plugin
- [Skalea](https://github.com/Ce1lo/Skalea) (bản fork từ [`ConradZn/Skalea`](https://github.com/ConradZn/Skalea)) — Bản vá hiện đủ 5 ô scale Retina HiDPI trong System Settings (`fix/five-tile-qhd-fhd`)
- [Radeonized](https://github.com/Ce1lo/Radeonized) — Driver Metal 3 cho AMD Radeon 660M kèm board profile Legion 5 `82RD` (`feat/legion-82rd`)
- [LegionToolkit-macOS](https://github.com/Ce1lo/LegionToolkit-macOS) — Ứng dụng thanh menu & bảng điều khiển macOS Universal cho laptop Lenovo Legion
- [S0ixSleep](https://github.com/Ce1lo/S0ixSleep) (`io.github.vikenzo196.S0ixSleep`) — Modern Standby trên AMD Rembrandt (`d3`, `l12`, CC6, `amd_pmc` SMU `OS_HINT`)
- `AMDZenPM` (`com.dinovn.AMDZenPM`) — Quản lý điện năng EPP/Boost cho Zen 3+
- `SimpleHDA` (`cn.laobamac.SimpleHDA`) — Hỗ trợ âm thanh trên macOS Tahoe
- `VoodooI2C` / `VoodooI2CHID` — Hỗ trợ touchpad Precision
- `IntelBluetoothFirmware` / `BlueToolFixup` — Bluetooth Intel AX210
- `USBToolBox` — Ánh xạ USB tùy chỉnh
