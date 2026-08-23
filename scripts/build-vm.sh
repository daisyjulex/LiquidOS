#!/bin/bash
# Build LiquidOS VM image using pmbootstrap in Docker

set -e

PMOS_VERSION="master"
WORKDIR="${PWD}/pmos-work"
IMAGE_NAME="liquidos-vm"

echo "=== LiquidOS VM Builder ==="

# Check Docker
if ! command -v docker &> /dev/null; then
    echo "Docker not found. Install Docker first."
    exit 1
fi

# Create work directory
mkdir -p "$WORKDIR"
cd "$WORKDIR"

# Clone pmbootstrap if needed
if [ ! -d "pmbootstrap" ]; then
    echo "Cloning pmbootstrap..."
    git clone --depth=1 https://gitlab.com/postmarketOS/pmbootstrap.git
fi

cd pmbootstrap

# Build Docker image with pmbootstrap
echo "Building pmbootstrap Docker image..."
docker build -t pmos-builder -f Dockerfile .

# Run pmbootstrap init (interactive first run)
if [ ! -f "../.pmbootstrap/config_liquid" ]; then
    echo "First run - configuring pmbootstrap..."
    docker run -it --rm \
        -v "$WORKDIR:/work" \
        -v "$HOME/.ssh:/root/.ssh:ro" \
        pmos-builder \
        ./pmbootstrap.py init
    
    # Save config
    cp -r ~/.local/var/pmbootstrap ../.pmbootstrap
    touch ../.pmbootstrap/config_liquid
fi

# Build packages
echo "Building LiquidOS packages..."
docker run -it --rm \
    --privileged \
    -v "$WORKDIR:/work" \
    -v "$WORKDIR/.pmbootstrap:/root/.local/var/pmbootstrap" \
    -v "$PWD/LiquidOS:/work/LiquidOS:ro" \
    pmos-builder \
    bash -c "
        cd /work/LiquidOS
        ./pmbootstrap.py build liquid-compositor liquid-phone liquid-contacts liquid-messages liquid-settings liquid-home
    "

# Create VM image
echo "Creating VM image..."
docker run -it --rm \
    --privileged \
    -v "$WORKDIR:/work" \
    -v "$WORKDIR/.pmbootstrap:/root/.local/var/pmbootstrap" \
    pmos-builder \
    bash -c "
        ./pmbootstrap.py install --image-size 2G --fde none
        ./pmbootstrap.py export
    "

# Copy result
cp /tmp/postmarketOS-export/*.qcow2 "$WORKDIR/${IMAGE_NAME}.qcow2" 2>/dev/null || true

echo "=== Done ==="
echo "VM image: $WORKDIR/${IMAGE_NAME}.qcow2"
echo ""
echo "To run:"
echo "  qemu-system-x86_64 -machine q35,accel=kvm -cpu host -m 2G \\"
echo "      -drive file=$WORKDIR/${IMAGE_NAME}.qcow2,format=qcow2,if=virtio \\"
echo "      -netdev user,id=net0,hostfwd=tcp::2222-:22 \\"
echo "      -device virtio-net-pci,netdev=net0 \\"
echo "      -display gtk,gl=on -vga virtio"