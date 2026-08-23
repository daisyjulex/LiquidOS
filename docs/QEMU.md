# Running LiquidOS in QEMU (Virtual)

## Quick Start with pmOS VM Image

### 1. Build VM Image
```bash
# In pmbootstrap
pmbootstrap init
# Vendor: liquid
# Device: qemu-amd64 (or qemu-arm64 for ARM)
# Enable all liquid-* packages

pmbootstrap build liquid-compositor liquid-phone liquid-contacts liquid-messages liquid-settings liquid-home
pmbootstrap install --image-size 2G
pmbootstrap export
```

### 2. Run with QEMU (x86_64)
```bash
# Find the generated image
ls /tmp/postmarketOS-export/*.qcow2

# Run
qemu-system-x86_64 \
    -machine q35,accel=kvm \
    -cpu host \
    -m 2G \
    -drive file=/tmp/postmarketOS-export/postmarketOS-*.qcow2,format=qcow2,if=virtio \
    -netdev user,id=net0,hostfwd=tcp::2222-:22 \
    -device virtio-net-pci,netdev=net0 \
    -display gtk,gl=on \
    -vga virtio \
    -usb -device usb-tablet
```

### 3. Run with QEMU (ARM64 - PinePhone emulation)
```bash
# Need UEFI firmware for ARM
# Install: edk2-aarch64 (Debian/Alpine) or qemu-efi-aarch64 (Arch)

qemu-system-aarch64 \
    -machine virt,gic-version=3 \
    -cpu cortex-a72 \
    -m 2G \
    -bios /usr/share/qemu-efi-aarch64/QEMU_EFI.fd \
    -drive file=/tmp/postmarketOS-export/postmarketOS-*.qcow2,format=qcow2,if=virtio \
    -netdev user,id=net0,hostfwd=tcp::2222-:22 \
    -device virtio-net-pci,netdev=net0 \
    -display gtk,gl=on \
    -device virtio-gpu-pci \
    -usb -device usb-tablet
```

## Alternative: Direct Alpine + LiquidOS Packages

### 1. Create Alpine VM
```bash
# Create disk
qemu-img create -f qcow2 liquidos-vm.qcow2 4G

# Install Alpine in VM (one-time)
qemu-system-x86_64 \
    -m 1G \
    -cdrom alpine-virt-3.20.0-x86_64.iso \
    -drive file=liquidos-vm.qcow2,format=qcow2 \
    -boot d
```

### 2. Install LiquidOS packages in VM
```bash
# Inside VM as root
apk add git meson ninja gcc musl-dev \
    wlroots0.17-dev wayland-dev libinput-dev \
    libxkbcommon-dev pixman-dev libdrm-dev mesa-dev \
    gtk4-dev libadwaita-dev glib-dev \
    modemmanager-dev ofono-dev sqlite-dev \
    folks-dev evolution-data-server-dev \
    json-glib-dev systemd-dev \
    linux-virt

# Clone and build
git clone https://github.com/your-repo/LiquidOS.git
cd LiquidOS
meson setup build --prefix=/usr
ninja -C build
ninja -C build install

# Enable services
rc-update add seatd
rc-update add dbus
rc-update add polkit
rc-update add networkmanager
rc-update add modemmanager
rc-update add ofono

# Start compositor
liquid-compositor
```

## SSH Access
```bash
# From host
ssh -p 2222 user@localhost
# Default user: user / password: 147147 (pmOS default)
```

## Testing Individual Apps
```bash
# Inside VM, with compositor running on wayland-0
WAYLAND_DISPLAY=wayland-0 liquid-phone
WAYLAND_DISPLAY=wayland-0 liquid-contacts
WAYLAND_DISPLAY=wayland-0 liquid-messages
WAYLAND_DISPLAY=wayland-0 liquid-settings
WAYLAND_DISPLAY=wayland-0 liquid-home
```

## Nested Wayland (for development on Linux host)
```bash
# Run compositor nested in existing Wayland session
WLR_RENDERER=vulkan \
WLR_DRM_DEVICES=/dev/dri/card0 \
liquid-compositor -c /etc/liquid/liquid.ini

# In another terminal
WAYLAND_DISPLAY=wayland-1 liquid-phone
```

## Troubleshooting

### No display / black screen
```bash
# Try software rendering
WLR_RENDERER=pixman liquid-compositor

# Or ensure virgl is working
# Host: needs mesa-vulkan-drivers, libvirglrenderer
# Guest: kernel with CONFIG_DRM_VIRTIO_GPU
```

### Modem not working in VM
```bash
# Use ofono with virtual modem
# Create /etc/ofono/testmodem.conf:
[Modem]
Driver=test
Interface=ttyVIRT

# Start ofono with test modem
ofonod -n -d 'test:*'
```

### Keyboard/mouse not captured
```bash
# Add tablet device
-usb -device usb-tablet

# Or use SPICE for better integration
-spice port=5930,disable-ticketing=on \
-device virtio-serial-pci \
-device virtserialport,chardev=spicechannel0,name=com.redhat.spice.0 \
-chardev spicevmc,id=spicechannel0,name=vdagent
```

## Minimal Test Script
```bash
#!/bin/bash
# test-liquidos.sh

IMG="postmarketOS-liquid-qemu-amd64.qcow2"
UEFI="/usr/share/edk2/aarch64/QEMU_EFI.fd"  # for ARM

if [[ "$1" == "arm" ]]; then
    qemu-system-aarch64 \
        -machine virt,gic-version=3 \
        -cpu cortex-a72 -m 2G \
        -bios "$UEFI" \
        -drive file="$IMG",format=qcow2,if=virtio \
        -netdev user,id=net0,hostfwd=tcp::2222-:22 \
        -device virtio-net-pci,netdev=net0 \
        -display gtk,gl=on \
        -device virtio-gpu-pci
else
    qemu-system-x86_64 \
        -machine q35,accel=kvm \
        -cpu host -m 2G \
        -drive file="$IMG",format=qcow2,if=virtio \
        -netdev user,id=net0,hostfwd=tcp::2222-:22 \
        -device virtio-net-pci,netdev=net0 \
        -display gtk,gl=on \
        -vga virtio
fi
```