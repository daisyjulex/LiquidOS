#!/bin/sh
# LiquidOS Auto-Installer for Alpine Linux (Correct Package Names)
# Run as root: wget -qO- https://raw.githubusercontent.com/daisyjulex/LiquidOS/main/scripts/install-liquidos-alpine.sh | sh

set -e

echo "=== LiquidOS Auto-Installer ==="
echo "Configurando repositórios edge..."
cat > /etc/apk/repositories << 'EOF'
https://dl-cdn.alpinelinux.org/alpine/edge/main
https://dl-cdn.alpinelinux.org/alpine/edge/community
https://dl-cdn.alpinelinux.org/alpine/edge/testing
EOF

echo "Limpando cache e atualizando..."
apk cache clean
apk update

echo "Verificando pacotes disponíveis..."
apk search -x gtk4-dev || echo "gtk4-dev not found, trying alternatives..."
apk search -x 'gtk4*' | head -20

echo "Instalando dependências de build..."
apk add git meson ninja gcc musl-dev linux-virt \
    wlroots-dev wayland-dev libinput-dev libxkbcommon-dev \
    pixman-dev libdrm-dev mesa-dev \
    gtk4-dev libadwaita-dev glib-dev \
    modemmanager-dev ofono-dev sqlite-dev \
    folks-dev evolution-data-server-dev json-glib-dev \
    dbus polkit seatd vulkan-loader vulkan-tools \
    openrc elogind

echo "Habilitando serviços..."
rc-update add seatd
rc-update add dbus
rc-update add polkit
rc-update add networkmanager
rc-update add modemmanager
rc-update add ofono
rc-update add elogind
rc-update add local

echo "Clonando LiquidOS..."
cd /root
git clone https://github.com/daisyjulex/LiquidOS.git
cd LiquidOS

echo "Compilando (pode demorar 10-20 min)..."
meson setup build --prefix=/usr -Dbuildtype=release
ninja -C build
ninja -C build install

echo "Configurando compositor..."
mkdir -p /etc/liquid
cp compositor/config/liquid.ini /etc/liquid/

echo "Criando auto-start..."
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

echo "=== LiquidOS instalado com sucesso! ==="
echo "Reiniciando em 5 segundos..."
sleep 5
reboot