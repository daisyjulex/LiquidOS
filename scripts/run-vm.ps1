<# 
.SYNOPSIS
    Run LiquidOS VM on Windows with QEMU
#>

param(
    [string]$Arch = "x86_64",  # x86_64 or aarch64
    [string]$DiskImage = "",
    [int]$MemoryGB = 2,
    [int]$Cpus = 2,
    [switch]$EnableKvm,
    [switch]$EnableGl,
    [switch]$SshForward
)

# Find QEMU
$qemu = if ($Arch -eq "aarch64") { "qemu-system-aarch64.exe" } else { "qemu-system-x86_64.exe" }
$qemuPath = (Get-Command $qemu -ErrorAction SilentlyContinue).Source
if (-not $qemuPath) {
    Write-Error "QEMU not found in PATH. Install: choco install qemu"
    exit 1
}

# Find disk image
if (-not $DiskImage) {
    $images = Get-ChildItem -Path ".\output", ".\pmos-work", ".\..\pmos-work" -Filter "*.qcow2" -Recurse -ErrorAction SilentlyContinue
    if ($images.Count -gt 0) {
        $DiskImage = $images[0].FullName
        Write-Host "Using disk: $DiskImage"
    } else {
        Write-Error "No .qcow2 disk image found. Build first or specify -DiskImage"
        exit 1
    }
}

if (-not (Test-Path $DiskImage)) {
    Write-Error "Disk image not found: $DiskImage"
    exit 1
}

# Build QEMU args
$args = @(
    "-machine", "q35,accel=kvm",
    "-cpu", "host",
    "-m", "${MemoryGB}G",
    "-smp", $Cpus,
    "-drive", "file=$DiskImage,format=qcow2,if=virtio",
    "-netdev", "user,id=net0,hostfwd=tcp::2222-:22",
    "-device", "virtio-net-pci,netdev=net0",
    "-usb", "-device", "usb-tablet"
)

if ($EnableGl) {
    $args += "-display", "gtk,gl=on", "-vga", "virtio"
} else {
    $args += "-display", "gtk"
}

if ($Arch -eq "aarch64") {
    $args[0] = "virt,gic-version=3"
    $args[1] = "cortex-a72"
    $uefi = "C:\Program Files\qemu\share\qemu-efi-aarch64\QEMU_EFI.fd"
    if (Test-Path $uefi) {
        $args = "-bios", $uefi, $args
    } else {
        Write-Warning "UEFI firmware not found at $uefi. Install qemu-efi-aarch64"
    }
    $args = $args | Where-Object { $_ -notmatch "vga" }
    $args += "-device", "virtio-gpu-pci"
}

Write-Host "Starting QEMU..." -ForegroundColor Green
Write-Host "$qemuPath $($args -join ' ')" -ForegroundColor Cyan

& $qemuPath @args