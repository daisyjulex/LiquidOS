# Building & Testing LiquidOS

## Prerequisites

- Alpine Linux or postmarketOS build environment
- `pmbootstrap` for device images
- Hardware: PinePhone (recommended), Pixel 3a/4a, or any mainline Linux phone
- **Virtual**: QEMU/KVM (Linux), Hyper-V/WSL2 (Windows), UTM (macOS)

## Quick Start (pmOS)

```bash
# Install pmbootstrap
git clone https://gitlab.com/postmarketOS/pmbootstrap.git
cd pmbootstrap
./pmbootstrap.py init

# Select vendor: liquid
# Select device: pinephone (or qemu-amd64/qemu-arm64 for VM)
# Enable: liquid-compositor, liquid-phone, liquid-contacts, liquid-messages, liquid-settings, liquid-home

# Build
./pmbootstrap.py build liquid-compositor liquid-phone liquid-contacts liquid-messages liquid-settings liquid-home

# Install to device
./pmbootstrap.py install
./pmbootstrap.py flasher flash_rootfs
```

## Virtual Testing (QEMU)

### Option 1: pmOS VM Image (Recommended)
```bash
# Build for QEMU
pmbootstrap init
# Device: qemu-amd64 (x86) or qemu-arm64 (ARM)

pmbootstrap build liquid-compositor liquid-phone liquid-contacts liquid-messages liquid-settings liquid-home
pmbootstrap install --image-size 2G
pmbootstrap export

# Run x86_64
qemu-system-x86_64 \
    -machine q35,accel=kvm -cpu host -m 2G \
    -drive file=/tmp/postmarketOS-export/postmarketOS-*.qcow2,format=qcow2,if=virtio \
    -netdev user,id=net0,hostfwd=tcp::2222-:22 \
    -device virtio-net-pci,netdev=net0 \
    -display gtk,gl=on -vga virtio -usb -device usb-tablet

# Run ARM64 (needs UEFI)
qemu-system-aarch64 \
    -machine virt,gic-version=3 -cpu cortex-a72 -m 2G \
    -bios /usr/share/qemu-efi-aarch64/QEMU_EFI.fd \
    -drive file=/tmp/postmarketOS-export/postmarketOS-*.qcow2,format=qcow2,if=virtio \
    -netdev user,id=net0,hostfwd=tcp::2222-:22 \
    -device virtio-net-pci,netdev=net0 \
    -display gtk,gl=on -device virtio-gpu-pci -usb -device usb-tablet
```

### Option 2: Alpine VM + Manual Install
```bash
# Create disk
qemu-img create -f qcow2 liquidos-vm.qcow2 4G

# Install Alpine
qemu-system-x86_64 -m 2G -cdrom alpine-virt-3.20.0-x86_64.iso -drive file=liquidos-vm.qcow2 -boot d
# In VM: setup-alpine (user: user, pass: user, root: root)

# SSH in and install LiquidOS
ssh -p 2222 user@localhost
su -
apk add git meson ninja gcc musl-dev linux-virt \
    wlroots0.17-dev wayland-dev libinput-dev libxkbcommon-dev \
    pixman-dev libdrm-dev mesa-dev mesa-vulkan-drivers \
    gtk4-dev libadwaita-dev glib-dev modemmanager-dev ofono-dev \
    sqlite-dev folks-dev evolution-data-server-dev json-glib-dev systemd-dev \
    dbus polkit seatd vulkan-loader

rc-update add seatd dbus polkit networkmanager modemmanager ofono local

cd /root && git clone https://github.com/your-repo/LiquidOS.git
cd LiquidOS && meson setup build --prefix=/usr && ninja -C build && ninja -C build install

mkdir -p /etc/liquid && cp compositor/config/liquid.ini /etc/liquid/

# Auto-start compositor
cat > /etc/local.d/liquidos.start << 'EOF'
#!/bin/sh
export WLR_RENDERER=vulkan
export WLR_DRM_DEVICES=/dev/dri/card0
export XDG_RUNTIME_DIR=/run/user/1000
mkdir -p "$XDG_RUNTIME_DIR" && chown user:user "$XDG_RUNTIME_DIR"
su - user -c "liquid-compositor -c /etc/liquid/liquid.ini" &
EOF
chmod +x /etc/local.d/liquidos.start

reboot
```

### Option 3: Docker + pmbootstrap (Linux)
```bash
cd LiquidOS
docker-compose up --build
# Output: ./output/liquidos-vm.qcow2
```

### Option 4: Windows (PowerShell)
```powershell
# Build in WSL2 or Linux, then run:
.\scripts\run-vm.ps1 -Arch x86_64 -DiskImage .\output\liquidos-vm.qcow2 -EnableGl
# Or batch:
.\scripts\run-vm.bat x86_64 .\output\liquidos-vm.qcow2
```

## SSH Access
```bash
ssh -p 2222 user@localhost
# Default: user / 147147 (pmOS) or user / user (Alpine manual)
```

## Testing Apps Individually
```bash
# With compositor running
WAYLAND_DISPLAY=wayland-0 liquid-phone
WAYLAND_DISPLAY=wayland-0 liquid-contacts
WAYLAND_DISPLAY=wayland-0 liquid-messages
WAYLAND_DISPLAY=wayland-0 liquid-settings
WAYLAND_DISPLAY=wayland-0 liquid-home
```

## Nested Wayland (Development on Linux Host)
```bash
# Terminal 1: Compositor
WLR_RENDERER=vulkan WLR_DRM_DEVICES=/dev/dri/card0 ./build/compositor/liquid-compositor

# Terminal 2: Apps
WAYLAND_DISPLAY=wayland-1 ./build/apps/phone/liquid-phone
```

## Troubleshooting

| Issue | Fix |
|-------|-----|
| Black screen | `WLR_RENDERER=pixman liquid-compositor` |
| No KVM | `sudo chmod 666 /dev/kvm` or enable Hyper-V/WSL2 |
| No virgl | Host needs `mesa-vulkan-drivers`, guest needs `CONFIG_DRM_VIRTIO_GPU` |
| Modem not working | Use ofono test modem: `ofonod -n -d 'test:*'` |
| Input capture | Add `-usb -device usb-tablet` or use SPICE |

## Manual Build (Meson)

```bash
# Install dependencies (Alpine)
apk add meson ninja gcc musl-dev \
    wlroots0.17-dev wayland-dev libinput-dev \
    libxkbcommon-dev pixman-dev libdrm-dev mesa-dev \
    gtk4-dev libadwaita-dev glib-dev \
    modemmanager-dev ofono-dev sqlite-dev \
    folks-dev evolution-data-server-dev \
    json-glib-dev systemd-dev

# Build
meson setup build --prefix=/usr
ninja -C build

# Install
ninja -C build install
```

## Architecture

```
┌─────────────────────────────────────┐
│        LiquidOS Compositor          │
│  (wlroots + custom liquid effects)  │
├─────────────────────────────────────┤
│  liquid-home  │ liquid-phone        │
│  liquid-contacts  liquid-messages   │
│  liquid-settings                    │
├─────────────────────────────────────┤
│  libliquid (shared animations)      │
├─────────────────────────────────────┤
│  ModemManager + oFono (telephony)   │
├─────────────────────────────────────┤
│  postmarketOS / Alpine Linux        │
│  Mainline Linux Kernel              │
└─────────────────────────────────────┘
```

## Liquid Effects System

The compositor provides a shared library (`libliquid.so`) with:

- **Spring physics** for natural motion
- **Morphing** between shapes/states
- **Particle bursts** on interactions
- **Ripple effects** on touch
- **Custom easing** (elastic, bounce, cubic)

Apps link against `libliquid` for consistent feel.

## Configuration

Edit `/etc/liquid/liquid.ini`:

```ini
[animations]
enabled = true
speed = 1.0
reduce_motion = false

[effects]
particles = true
ripples = true
particle_density = 1.0

[appearance]
theme = liquid-blue
corner_radius = 16
blur_radius = 20
```

## Minimal Design Decisions

| Feature | Included | Reason |
|---------|----------|--------|
| Phone/SMS/Contacts | Yes | Core purpose |
| Home/Launcher | Yes | App grid + quick settings |
| Settings | Minimal | Display, Sound, Network, About |
| Browser | No | Use desktop |
| App Store | No | No 3rd party apps |
| Bluetooth File Transfer | No | iOS-style decision |
| File Manager | No | No exposed filesystem |
| Background Apps | No | Single focus |

## License

GPL-3.0-only