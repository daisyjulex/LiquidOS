#!/bin/bash
# Quick VM test using Alpine Linux + LiquidOS packages
# Run this on a Linux host with KVM

set -e

VM_NAME="liquidos-test"
DISK_SIZE="4G"
RAM="2G"
CPUS="2"

echo "=== LiquidOS Quick VM Test ==="

# Check KVM
if [ ! -r /dev/kvm ]; then
    echo "KVM not accessible. Run: sudo chmod 666 /dev/kvm"
    exit 1
fi

# Download Alpine if needed
ALPINE_ISO="alpine-virt-3.20.0-x86_64.iso"
if [ ! -f "$ALPINE_ISO" ]; then
    echo "Downloading Alpine Linux..."
    wget -q "https://dl-cdn.alpinelinux.org/alpine/v3.20/releases/x86_64/$ALPINE_ISO"
fi

# Create disk
DISK="${VM_NAME}.qcow2"
if [ ! -f "$DISK" ]; then
    echo "Creating disk..."
    qemu-img create -f qcow2 "$DISK" "$DISK_SIZE"
fi

# Step 1: Install Alpine (run once)
if [ ! -f ".alpine_installed" ]; then
    echo ""
    echo "=== STEP 1: Install Alpine Linux ==="
    echo "In the VM installer, run: setup-alpine"
    echo "  - Keyboard: us/us"
    echo "  - Hostname: liquidos"
    echo "  - Interface: eth0, dhcp"
    echo "  - Root password: root"
    echo "  - Timezone: UTC"
    echo "  - Proxy: none"
    echo "  - Mirror: 1 (CDN)"
    echo "  - User: user (password: user)"
    echo "  - SSH: openssh"
    echo "  - Disk: sys, /dev/vda, yes"
    echo "  - Reboot when done"
    echo ""
    read -p "Press Enter to start Alpine installer..."

    qemu-system-x86_64 \
        -machine q35,accel=kvm \
        -cpu host \
        -m "$RAM" \
        -smp "$CPUS" \
        -drive file="$DISK",format=qcow2,if=virtio \
        -cdrom "$ALPINE_ISO" \
        -boot d \
        -netdev user,id=net0,hostfwd=tcp::2222-:22 \
        -device virtio-net-pci,netdev=net0 \
        -display gtk,gl=on \
        -vga virtio \
        -usb -device usb-tablet

    touch .alpine_installed
fi

# Step 2: Install LiquidOS packages
echo ""
echo "=== STEP 2: Install LiquidOS in VM ==="
echo "SSH into VM and run the install script:"
echo ""
echo "  ssh -p 2222 user@localhost"
echo "  # Password: user"
echo "  su -"
echo "  # Password: root"
echo ""
cat << 'INSTALL_EOF'
# Inside VM as root:

# Add testing repos for newer packages
echo "https://dl-cdn.alpinelinux.org/alpine/edge/testing" >> /etc/apk/repositories
echo "https://dl-cdn.alpinelinux.org/alpine/edge/main" >> /etc/apk/repositories
apk update

# Install build dependencies
apk add git meson ninja gcc musl-dev linux-virt \
    wlroots0.17-dev wayland-dev libinput-dev \
    libxkbcommon-dev pixman-dev libdrm-dev mesa-dev mesa-vulkan-drivers \
    gtk4-dev libadwaita-dev glib-dev \
    modemmanager-dev ofono-dev sqlite-dev \
    folks-dev evolution-data-server-dev \
    json-glib-dev systemd-dev \
    dbus polkit seatd \
    vulkan-loader vulkan-tools

# Enable services
rc-update add seatd
rc-update add dbus
rc-update add polkit
rc-update add networkmanager
rc-update add modemmanager
rc-update add ofono
rc-update add local

# Clone and build LiquidOS
cd /root
git clone https://github.com/your-repo/LiquidOS.git
cd LiquidOS
meson setup build --prefix=/usr -Dbuildtype=release
ninja -C build
ninja -C build install

# Create compositor config
mkdir -p /etc/liquid
cp compositor/config/liquid.ini /etc/liquid/

# Create startup script
cat > /usr/local/bin/start-liquidos << 'EOF'
#!/bin/sh
export WLR_RENDERER=vulkan
export WLR_DRM_DEVICES=/dev/dri/card0
export XDG_RUNTIME_DIR=/run/user/1000
mkdir -p "$XDG_RUNTIME_DIR"
chown user:user "$XDG_RUNTIME_DIR"
exec liquid-compositor -c /etc/liquid/liquid.ini
EOF
chmod +x /usr/local/bin/start-liquidos

# Auto-login user and start compositor
mkdir -p /etc/local.d
cat > /etc/local.d/liquidos.start << 'EOF'
#!/bin/sh
su - user -c "start-liquidos" &
EOF
chmod +x /etc/local.d/liquidos.start

echo "LiquidOS installed! Reboot to test."
INSTALL_EOF

echo ""
echo "After installation, reboot VM and it should start LiquidOS automatically."
echo ""
echo "To run VM after install:"
echo "  qemu-system-x86_64 -machine q35,accel=kvm -cpu host -m $RAM -smp $CPUS \\"
echo "      -drive file=$DISK,format=qcow2,if=virtio \\"
echo "      -netdev user,id=net0,hostfwd=tcp::2222-:22 \\"
echo "      -device virtio-net-pci,netdev=net0 \\"
echo "      -display gtk,gl=on -vga virtio -usb -device usb-tablet"