@echo off
REM Run LiquidOS VM on Windows
REM Usage: run-vm.bat [x86_64|aarch64] [disk_image.qcow2]

set ARCH=%1
set DISK=%2

if "%ARCH%"=="" set ARCH=x86_64
if "%DISK%"=="" (
    for /r "output" %%f in (*.qcow2) do set DISK=%%f
    for /r "pmos-work" %%f in (*.qcow2) do set DISK=%%f
    for /r "..\pmos-work" %%f in (*.qcow2) do set DISK=%%f
)

if "%DISK%"=="" (
    echo No disk image found. Build first or specify path.
    echo Usage: run-vm.bat [x86_64|aarch64] [disk_image.qcow2]
    pause
    exit /b 1
)

echo Using disk: %DISK%
echo Architecture: %ARCH%

if "%ARCH%"=="aarch64" (
    set QEMU=qemu-system-aarch64.exe
    set MACHINE=virt,gic-version=3
    set CPU=cortex-a72
    set UEFI=C:\Program Files\qemu\share\qemu-efi-aarch64\QEMU_EFI.fd
    set EXTRA=-device virtio-gpu-pci
) else (
    set QEMU=qemu-system-x86_64.exe
    set MACHINE=q35,accel=kvm
    set CPU=host
    set UEFI=
    set EXTRA=-vga virtio
)

if not exist "%QEMU%" (
    echo QEMU not found: %QEMU%
    echo Install with: choco install qemu
    pause
    exit /b 1
)

echo Starting %QEMU%...

"%QEMU%" ^
    -machine %MACHINE% ^
    -cpu %CPU% ^
    -m 2G ^
    -smp 2 ^
    -drive file=%DISK%,format=qcow2,if=virtio ^
    -netdev user,id=net0,hostfwd=tcp::2222-:22 ^
    -device virtio-net-pci,netdev=net0 ^
    -display gtk,gl=on ^
    %EXTRA% ^
    -usb -device usb-tablet ^
    %UEFI_ARGS%

pause