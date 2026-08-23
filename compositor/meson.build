project('liquid-compositor', 'c',
  version: '0.1.0',
  default_options: [
    'warning_level=2',
    'werror=false',
    'c_std=c11',
    'buildtype=release',
    'strip=true'
  ])

# Dependencies
wlroots_dep = dependency('wlroots-0.20', version: '>=0.20.0')
wayland_server_dep = dependency('wayland-server', version: '>=1.22.0')
wayland_client_dep = dependency('wayland-client', version: '>=1.22.0')
xkbcommon_dep = dependency('xkbcommon', version: '>=1.5.0')
libinput_dep = dependency('libinput', version: '>=1.22.0')
udev_dep = dependency('libudev')
pixman_dep = dependency('pixman-1')
gbm_dep = dependency('gbm')
drm_dep = dependency('libdrm')
glesv2_dep = dependency('glesv2')
egl_dep = dependency('egl')
systemd_dep = dependency('libsystemd', required: false)
glib_dep = dependency('glib-2.0', version: '>=2.76.0')
gio_dep = dependency('gio-2.0', version: '>=2.76.0')
json_dep = dependency('json-glib-1.0', required: false)

# Compiler flags
c_args = [
  '-DWLR_USE_UNSTABLE',
  '-D_GNU_SOURCE',
  '-Wall',
  '-Wextra',
  '-Wno-unused-parameter',
]

# Sources
compositor_sources = [
  'src/main.c',
  'src/compositor.c',
  'src/output.c',
  'src/input.c',
  'src/seat.c',
  'src/layer_shell.c',
  'src/xdg_shell.c',
  'src/animation.c',
  'src/physics.c',
  'src/liquid_effects.c',
  'src/config.c',
  'src/ipc.c',
]

# Liquid effects library (shared for apps)
liquid_sources = [
  'src/liquid/liquid_animation.c',
  'src/liquid/liquid_physics.c',
  'src/liquid/liquid_morph.c',
  'src/liquid/liquid_particle.c',
  'src/liquid/liquid_ripple.c',
]

# Build compositor
executable('liquid-compositor', compositor_sources,
  dependencies: [
    wlroots_dep, wayland_server_dep, wayland_client_dep,
    xkbcommon_dep, libinput_dep, udev_dep, pixman_dep,
    gbm_dep, drm_dep, glesv2_dep, egl_dep, glib_dep, gio_dep
  ],
  c_args: c_args,
  install: true,
  install_dir: '/usr/bin'
)

# Build liquid effects shared library
shared_library('liquid', liquid_sources,
  dependencies: [glib_dep, gio_dep, json_dep],
  c_args: c_args,
  version: '0.1.0',
  soversion: '0',
  install: true,
  install_dir: '/usr/lib'
)

# Headers
install_headers([
  'include/liquid/liquid.h',
  'include/liquid/liquid_animation.h',
  'include/liquid/liquid_physics.h',
  'include/liquid/liquid_morph.h',
  'include/liquid/liquid_particle.h',
  'include/liquid/liquid_ripple.h',
], subdir: 'liquid')

# Config file
configure_file(
  input: 'config/liquid.ini',
  output: 'liquid.ini',
  install: true,
  install_dir: '/etc/liquid'
)

# Systemd service
configure_file(
  input: 'systemd/liquid-compositor.service.in',
  output: 'liquid-compositor.service',
  install: true,
  install_dir: '/usr/lib/systemd/system'
)

# Desktop entry for greeter
desktop_file = configure_file(
  input: 'data/liquid.desktop.in',
  output: 'liquid.desktop',
  install: true,
  install_dir: '/usr/share/wayland-sessions'
)

# Tests
if get_option('build_tests')
  test('compositor-unit', executable('test-compositor', 'tests/test_compositor.c',
    dependencies: [wlroots_dep, glib_dep, check_dep]))
endif