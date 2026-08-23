<# 
.SYNOPSIS
    LiquidOS Quick VM Setup - Alpine Linux + Auto Install
    Run this in PowerShell as Administrator
#>

param(
    [string]$WorkDir = "C:\LiquidOS-VM",
    [int]$MemoryGB = 2,
    [int]$DiskSizeGB = 4,
    [switch]$DownloadQemu,
    [switch]$SkipAlpineInstall
)

$ErrorActionPreference = "Stop"

function Write-Log { param($Msg) Write-Host "[$(Get-Date -Format HH:mm:ss)] $Msg" -ForegroundColor Cyan }
function Write-Err { param($Msg) Write-Host "[$(Get-Date -Format HH:mm:ss)] ERRO: $Msg" -ForegroundColor Red; exit 1 }

# 1. Verificar/Instalar QEMU
Write-Log "Verificando QEMU..."
$qemuPath = (Get-Command "qemu-system-x86_64.exe" -ErrorAction SilentlyContinue).Source
if (-not $qemuPath) {
    if ($DownloadQemu -or (Read-Host "QEMU não encontrado. Instalar via Chocolatey? (s/n)") -eq 's') {
        if (-not (Get-Command choco -ErrorAction SilentlyContinue)) {
            Write-Log "Instalando Chocolatey..."
            Set-ExecutionPolicy Bypass -Scope Process -Force
            [System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072
            iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))
        }
        Write-Log "Instalando QEMU..."
        choco install qemu -y --no-progress
        $qemuPath = (Get-Command "qemu-system-x86_64.exe" -ErrorAction SilentlyContinue).Source
    } else {
        Write-Err "QEMU necessário. Instale: choco install qemu"
    }
}
Write-Log "QEMU: $qemuPath"

# 2. Preparar diretório
Write-Log "Criando diretório de trabalho: $WorkDir"
New-Item -ItemType Directory -Force -Path $WorkDir | Out-Null
Set-Location $WorkDir

# 3. Baixar Alpine ISO
$alpineIso = "alpine-virt-3.20.0-x86_64.iso"
$alpineUrl = "https://dl-cdn.alpinelinux.org/alpine/v3.20/releases/x86_64/$alpineIso"
if (-not (Test-Path $alpineIso)) {
    Write-Log "Baixando Alpine Linux (~100MB)..."
    try { Invoke-WebRequest -Uri $alpineUrl -OutFile $alpineIso -UseBasicParsing }
    catch { Write-Err "Falha ao baixar Alpine: $_" }
}
Write-Log "Alpine ISO: $(Get-Item $alpineIso).FullName"

# 4. Criar disco VM
$diskFile = "liquidos-vm.qcow2"
if (-not (Test-Path $diskFile)) {
    Write-Log "Criando disco VM (${DiskSizeGB}GB)..."
    & $qemuPath -img create -f qcow2 $diskFile "${DiskSizeGB}G"
}

# 5. Função para rodar VM
function Start-VM {
    param($BootOrder = "d", $ExtraArgs = "")
    $args = @(
        "-machine", "q35,accel=kvm",
        "-cpu", "host",
        "-m", "${MemoryGB}G",
        "-smp", "2",
        "-drive", "file=$diskFile,format=qcow2,if=virtio",
        "-netdev", "user,id=net0,hostfwd=tcp::2222-:22",
        "-device", "virtio-net-pci,netdev=net0",
        "-display", "gtk,gl=on",
        "-vga", "virtio",
        "-usb", "-device", "usb-tablet",
        "-boot", $BootOrder
    )
    if ($BootOrder -eq "d") { $args += "-cdrom", $alpineIso }
    Write-Log "Iniciando VM..."
    & $qemuPath @args @ExtraArgs
}

# 6. Instalar Alpine (se não skip)
if (-not $SkipAlpineInstall) {
    Write-Log "=== PASSO 1: Instalar Alpine Linux ==="
    Write-Log "No instalador Alpine, use estas respostas:"
    Write-Log "  Keyboard: us / us"
    Write-Log "  Hostname: liquidos"
    Write-Log "  Interface: eth0, dhcp"
    Write-Log "  Root password: root"
    Write-Log "  Timezone: UTC"
    Write-Log "  Proxy: none"
    Write-Log "  Mirror: 1 (f / CDN)"
    Write-Log "  User: user (password: user)"
    Write-Log "  SSH: openssh"
    Write-Log "  Disk: sys, /dev/vda, yes"
    Write-Log "  Reboot quando terminar"
    Write-Log ""
    Read-Host "Pressione ENTER para iniciar instalador Alpine..."
    
    Start-VM -BootOrder "d"
    
    Write-Log "Alpine instalado. VM reiniciou?"
    Read-Host "Pressione ENTER quando VM estiver no login..."
}

# 7. Instalar LiquidOS via SSH
Write-Log "=== PASSO 2: Instalar LiquidOS ==="
Write-Log "Conectando via SSH (porta 2222)..."

# Aguardar SSH ficar disponível
for ($i=0; $i -lt 30; $i++) {
    try {
        $test = ssh -o ConnectTimeout=3 -o StrictHostKeyChecking=no -p 2222 user@localhost "echo ok" 2>$null
        if ($test -like "*ok*") { break }
    } catch {}
    Start-Sleep 2
}

# Script de instalação remoto
$installScript = @'
set -e
echo "=== Instalando dependências ==="
echo "https://dl-cdn.alpinelinux.org/alpine/edge/testing" >> /etc/apk/repositories
echo "https://dl-cdn.alpinelinux.org/alpine/edge/main" >> /etc/apk/repositories
apk update
apk add git meson ninja gcc musl-dev linux-virt \
    wlroots0.17-dev wayland-dev libinput-dev libxkbcommon-dev \
    pixman-dev libdrm-dev mesa-dev mesa-vulkan-drivers \
    gtk4-dev libadwaita-dev glib-dev modemmanager-dev ofono-dev \
    sqlite-dev folks-dev evolution-data-server-dev json-glib-dev systemd-dev \
    dbus polkit seatd vulkan-loader vulkan-tools

echo "=== Habilitando serviços ==="
rc-update add seatd
rc-update add dbus
rc-update add polkit
rc-update add networkmanager
rc-update add modemmanager
rc-update add ofono
rc-update add local

echo "=== Clonando e compilando LiquidOS ==="
cd /root
git clone https://github.com/SEU_USUARIO/LiquidOS.git
cd LiquidOS
meson setup build --prefix=/usr -Dbuildtype=release
ninja -C build
ninja -C build install

echo "=== Configurando compositor ==="
mkdir -p /etc/liquid
cp compositor/config/liquid.ini /etc/liquid/

echo "=== Auto-start compositor ==="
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

mkdir -p /etc/local.d
cat > /etc/local.d/liquidos.start << 'EOF'
#!/bin/sh
su - user -c "start-liquidos" &
EOF
chmod +x /etc/local.d/liquidos.start

echo "=== LiquidOS instalado! Reiniciando ==="
reboot
'@

# Substituir SEU_USUARIO se necessário
$installScript = $installScript -replace 'SEU_USUARIO', 'SEU_USUARIO_AQUI'

Write-Log "Executando instalação remota (pode demorar 10-20 min)..."
Write-Log "Senha do root: root"

ssh -o StrictHostKeyChecking=no -p 2222 user@localhost "su -c '$($installScript -replace "'", "''")'"

Write-Log "=== INSTALAÇÃO CONCLUÍDA ==="
Write-Log "VM vai reiniciar e iniciar LiquidOS automaticamente."
Write-Log ""
Write-Log "Para rodar depois:"
Write-Log "  cd $WorkDir"
Write-Log "  .\run-liquidos.vm.bat"
'@

# Salvar script principal
$mainScript = $installScript
Set-Content -Path "$WorkDir\setup-liquidos-vm.ps1" -Value $mainScript -Encoding UTF8

# Criar runner simples
$runner = @"
@echo off
cd /d "$WorkDir"
"$qemuPath" ^
    -machine q35,accel=kvm ^
    -cpu host ^
    -m ${MemoryGB}G ^
    -smp 2 ^
    -drive file=$diskFile,format=qcow2,if=virtio ^
    -netdev user,id=net0,hostfwd=tcp::2222-:22 ^
    -device virtio-net-pci,netdev=net0 ^
    -display gtk,gl=on ^
    -vga virtio ^
    -usb -device usb-tablet
pause
"@
Set-Content -Path "$WorkDir\run-liquidos-vm.bat" -Value $runner -Encoding ASCII

Write-Log ""
Write-Log "========================================"
Write-Log "SETUP CRIADO EM: $WorkDir"
Write-Log "========================================"
Write-Log ""
Write-Log "PRÓXIMOS PASSOS:"
Write-Log "1. Edite setup-liquidos-vm.ps1 e substitua SEU_USUARIO_AQUI pelo seu usuário GitHub"
Write-Log "2. Rode: .\setup-liquidos-vm.ps1"
Write-Log "3. Siga as instruções na tela"
Write-Log "4. Depois use: .\run-liquidos-vm.bat"
Write-Log ""
Read-Host "Pressione ENTER para sair"