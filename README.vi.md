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

---

## Điểm nổi bật

- **RTX 3060 Laptop 6GB — Tăng tốc Metal 4 đầy đủ** thông qua [`Ce1lo/NVDriver`](https://github.com/Ce1lo/NVDriver) (`NVRMOpen.kext` + `NVGeForce.kext` nằm trong AuxKC).
- **Chỉnh độ sáng phần cứng PWM gốc trên RTX 3060 (`AppleBacklightDisplay` + phím cứng `F5`/`F6` hoạt động)** thông qua [`ACPI-Source/SSDT-NBCI-BL.dsl`](ACPI-Source/SSDT-NBCI-BL.dsl):
  - Khắc phục lỗi `NBCI` `Arg2 == 0x14` (`GETBACKLIGHT`) của Lenovo trả về `Package (0x20)` kèm phần tử thừa chưa khởi tạo bằng cách trả về `Package (0x07)` gọn chuẩn (chỉ áp dụng cho Darwin).
  - Định tuyến truy vấn độ sáng EC `_Q11`/`_Q12` → `\_SB.PCI0.GPP0.PEGP.EDP0` (`0x87`/`0x86`) + `VPC0` (`0x80`).
  - Đổi tên có chọn lọc `\OSTP` → `\XOST` để đặt `\TPOS = 0x70` và `EC0.OSTY = 0x06` (chế độ OS Win10/11) chỉ trên Darwin — giữ nguyên `OSTB`/`HPET._STA`, `_OSI` toàn cục, S0ix và Windows — giúp EC của Lenovo phát `_Q11`/`_Q12` khi bấm **phím cứng `F5`/`F6`** (đã kiểm chứng thực tế: `BrightnessPanel = EDP0`, HUD độ sáng macOS gốc mượt mà).
- **Modern Standby (`S0ixSleep`) hoạt động ổn định** trên cả **sạc AC và pin** (`wait=2`, `amd_cstate=1`, `safety=0`, `ec_wake=15,32`), tắt đèn nút nguồn đúng cách và wake sạch bằng nút nguồn (`_Q32`) hoặc mở nắp (`_Q15`).
- **Tản nhiệt CPU & quản lý điện năng Zen 3+** qua `AMDZenPM.kext` (`EPP = 200`) + công cụ userspace [`Scripts/zenpm_ctl.c`](Scripts/zenpm_ctl.c) để bật/tắt Boost và đổi EPP trực tiếp (giảm nhiệt độ idle từ khoảng `67°C / 25 W` xuống `45–50°C / 10–13 W`).
- **Wi-Fi Intel AX210, AWDL / AirDrop & Bluetooth** qua [`Ce1lo/ForbiddenItlwm`](https://github.com/Ce1lo/ForbiddenItlwm) (`v0.8.0` + PR `#196` `DVACT_WAKEUP` retry) + `BTLEAdvFixup` (`v0.9.15` + PR `#212` sửa lỗi `SIGBUS` bằng process-private COW + `-btleadvlemouse`) + `IntelBluetoothFirmware` + `BlueToolFixup` + công cụ tùy chọn [`Scripts/legion_bt_reset.c`](Scripts/legion_bt_reset.c).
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
- Tăng tốc đồ họa Metal 4 trên RTX 3060 Laptop 6GB (`NVDriver` [`legion/mega-7936f1f-metal4-rt-av1`](https://github.com/Ce1lo/NVDriver/tree/legion/mega-7936f1f-metal4-rt-av1): Metal 4 PR `#49`, Metal 3 Ray Tracing `#78`, giải mã phần cứng AV1 NVDEC `#42`/`#50`, ưu tiên GPU WindowServer `#56`, Preemption `#57`, VRAM pool `#60`/`#59`, fix multi-planar IOSurface `40f4c93`, fix rút HDMI `#68`, và Vulkan NVK / OpenGL Zink WSI `#80`, cài vào `/Library/Extensions/` + AuxKC)
- Thanh trượt độ sáng PWM phần cứng gốc của RTX 3060 **và phím cứng `F5`/`F6`** (`AppleBacklightDisplay`, `BrightnessPanel = EDP0`, `OSTP -> XOST` `TPOS=0x70` / `EC0.OSTY=0x06`, `_Q11`/`_Q12` → `PEGP.EDP0`)
- Màn hình trong `2560×1440` ở `165Hz` + HiDPI scale
- Modern Standby (`S0ixSleep`) sleep/wake trên cả sạc AC và pin (thời gian chuyển trước khi sleep ~15–25 giây)
- Tản nhiệt CPU & tùy chỉnh Boost/EPP (`AMDZenPM` + `zenpm_ctl.c`)
- Wi-Fi Intel AX210 (`ForbiddenItlwm` `v0.8.0` + PR `#196` `DVACT_WAKEUP` retry + AWDL theo nhu cầu + `AirPodsMode` từ PR `#178`) & Bluetooth (`BTLEAdvFixup` `v0.9.15` + PR `#212` COW + `-btleadvlemouse`)
- Loa ngoài & cổng combo 3.5mm Realtek ALC257 (tự khôi phục sau khi wake từ S0ix)
- LAN Ethernet Realtek RTL8111 (`v3.0.2`)
- Cảm biến Lenovo EC/WMI, Conservation Mode (giữ pin), FnLock & Custom Mode (`0xFF`) qua `ReYogaSMC` `v2.2.3` ([`feat/legion-gen7-custom-mode`](https://github.com/Ce1lo/ReYogaSMC/tree/feat/legion-gen7-custom-mode)) và app [`LegionToolkit-macOS` `v1.2.0`](https://github.com/Ce1lo/LegionToolkit-macOS) (telemetry GPU live, tích hợp Auto HiDPI & đảo cuộn chuột, kiểm tra cập nhật GitHub)

### Lưu ý / Hạn chế đã biết
- **Điện năng khi S0ix:** Modern Standby trên Rembrandt tiêu thụ ~`4.2 W` công suất package SoC (ước tính ~`6–7 W` toàn hệ thống). **Không dùng `debug.s0ix.amd_cstate=2`** (gây treo khi wake trên firmware này).
- **Cắm nóng màn hình ngoài:** Đã tích hợp bản vá topology rút HDMI (`#68`, [`fix/hdmi-unplug-topology`](https://github.com/Ce1lo/NVDriver/tree/fix/hdmi-unplug-topology)) vào `legion/mega-7936f1f-metal4-rt-av1` để test thực tế sau reboot.
- **Icon `ExpressCard.menu` trên thanh Menu Bar:** Dù đã đặt `built-in = <01>` trên `GPP0`/`PEGP`/`HDAU`, `IOPCIFamily` vẫn ghi đè về `<00>` do phần cứng `GPP0` báo `IOPCIHotPlug = Yes`. Chỉ cần giữ `Cmd + kéo` icon ra khỏi thanh menu (hoặc ẩn bằng Ice / Hidden Bar).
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
│       ├── Kexts/                    # Các kext đi kèm (AMDZenPM đã tinh chỉnh EPP=200)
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
│   ├── zenpm_ctl.c                   # Công cụ CLI quyền root điều khiển Boost/EPP của AMDZenPM
│   └── legion_bt_reset.c             # Công cụ tùy chọn reset/re-enumerate USB Bluetooth Intel AX210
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

### 4. Công cụ tùy chọn reset Bluetooth Intel AX210 (`legion-bt-reset`)
```bash
clang -O2 Scripts/legion_bt_reset.c -framework IOKit -framework CoreFoundation -o legion-bt-reset
```

---

## Ghi công & Dự án nguồn

- [Acidanthera](https://github.com/acidanthera) — OpenCorePkg, Lilu, VirtualSMC, AppleALC, BrightnessKeys, RestrictEvents, NVMeFix
- [NVDriver](https://github.com/Ce1lo/NVDriver) (bản fork từ upstream `lzhoang2801` / GSP-RM macOS NVIDIA driver stack)
- [ForbiddenItlwm](https://github.com/Ce1lo/ForbiddenItlwm) (bản fork từ [`retropineaple/ForbiddenItlwm`](https://github.com/retropineaple/ForbiddenItlwm))
- [ReYogaSMC](https://github.com/Ce1lo/ReYogaSMC) — Lenovo EC/WMI kext & VirtualSMC plugin
- [LegionToolkit-macOS](https://github.com/Ce1lo/LegionToolkit-macOS) — Ứng dụng thanh menu & bảng điều khiển macOS Universal cho laptop Lenovo Legion
- `S0ixSleep` (`io.github.vikenzo196.S0ixSleep`) — Modern Standby trên AMD Rembrandt
- `AMDZenPM` (`com.dinovn.AMDZenPM`) — Quản lý điện năng EPP/Boost cho Zen 3+
- `SimpleHDA` (`cn.laobamac.SimpleHDA`) — Hỗ trợ âm thanh trên macOS Tahoe
- `VoodooI2C` / `VoodooI2CHID` — Hỗ trợ touchpad Precision
- `IntelBluetoothFirmware` / `BlueToolFixup` — Bluetooth Intel AX210
- `USBToolBox` — Ánh xạ USB tùy chỉnh
