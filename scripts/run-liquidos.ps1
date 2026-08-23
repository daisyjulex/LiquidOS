<# 
.SYNOPSIS
    LiquidOS VM Launcher - Simple one-click run
    Usage: .\run-liquidos.ps1
#>

param(
    [string]$WorkDir = "C:\LiquidOS-VM",
    [int]$MemoryGB = 2,
    [switch]$InstallMode
)

$ErrorActionPreference = "Stop"

function Write-Log { param($Msg) Write-Host "[$(Get-Date -Format HH:mm:ss)] $Msg" -ForegroundColor Cyan }

# Localizar QEMU
$qemu = (Get-Command "qemu-system-x86_64.exe" -ErrorAction SilentlyContinue).Source
if (-not $qemu) {
    Write-Host "QEMU não encontrado!" -ForegroundColor Red
    Write-Host "Instale: choco install qemu" -ForegroundColor Yellow
    exit 1
}

# Criar/verificar diretório
New-Item -ItemType Directory -Force -Path $WorkDir | Out-Null
Set-Location $WorkDir

$disk = "liquidos-vm.qcow2"
$iso  = "alpine-virt-3.20.0-x86_64.iso"

if ($InstallMode -or -not (Test-Path $disk)) {
    Write-Log "=== MODO INSTALAÇÃO ==="
    
    # Baixar Alpine se necessário
    if (-not (Test-Path $iso)) {
        Write-Log "Baixando Alpine Linux..."
        Invoke-WebRequest "https://dl-cdn.alpinelinux.org/alpine/v3.20/releases/x86_64/$iso" -OutFile $iso
    }
    
    # Criar disco
    if (-not (Test-Path $disk)) {
        Write-Log "Criando disco 4GB..."
        & $qemu -img create -f qcow2 $disk 4G
    }
    
    Write-Log "Iniciando instalador Alpine..."
    Write-Log "Use: user/user, root/root, ssh=openssh, disk=sys /dev/vda"
    Read-Host "ENTER para continuar"
    
    & $qemu -machine q35,accel=kvm -cpu host -m ${MemoryGB}G -smp 2 `
        -drive file=$disk,format=qcow2,if=virtio `
        -cdrom $iso -boot d `
        -netdev user,id=net0,hostfwd=tcp::2222-:22 -device virtio-net-pci,netdev=net0 `
        -display gtk,gl=on -vga virtio -usb -device usb-tablet
    
    Write-Log "Alpine instalado. Agora rode o auto-installer:"
    Write-Log "  ssh -p 2222 user@localhost"
    Write-Log "  su - (senha: root)"
    Write-Log "  wget -qO- https://raw.githubusercontent.com/SEU_USUARIO/LiquidOS/main/scripts/install-liquidos-alpine.sh | sh"
    exit 0
}

# Modo execução normal
if (-not (Test-Path $disk)) {
    Write-Host "Disco não encontrado. Rode com -InstallMode primeiro." -ForegroundColor Red
    exit 1
}

Write-Log "Iniciando LiquidOS VM..."
& $qemu -machine q35,accel=kvm -cpu host -m ${MemoryGB}G -smp 2 `
    -drive file=$disk,format=qcow2,if=virtio `
    -netdev user,id=net0,hostfwd=tcp::2222-:22 -device virtio-net-pci,netdev=net0 `
    -display gtk,gl=on -vga virtio -usb -device usb-tablet