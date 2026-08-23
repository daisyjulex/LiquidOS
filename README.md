# LiquidOS

Minimal mobile OS with liquid-style UI. Only Phone, Contacts, Messages.

## Architecture

- **Base**: postmarketOS (Alpine Linux, mainline kernel)
- **Display**: Wayland + wlroots custom compositor (liquid animations)
- **Apps**: Native GTK4/libadwaita (Phone, Contacts, Messages)
- **Telephony**: ModemManager + oFono + custom RIL
- **Init**: systemd + custom units

## Target Hardware

- PinePhone (Pro) - mainline kernel support
- Pixel 3a/4a/5a - mainline kernel (via pmaports)
- Generic ARM64 UEFI devices

## Build

```bash
# Requires pmbootstrap
pmbootstrap init --vendor liquid --device pinephone
pmbootstrap install
pmbootstrap flasher flash_rootfs
```