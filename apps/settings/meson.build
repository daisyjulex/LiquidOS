project('liquid-settings', 'c',
  version: '0.1.0',
  default_options: [
    'warning_level=2',
    'c_std=c11',
    'buildtype=release',
    'strip=true'
  ])

gtk_dep = dependency('gtk4', version: '>=4.12')
libadwaita_dep = dependency('libadwaita-1', version: '>=1.4')
glib_dep = dependency('glib-2.0', version: '>=2.76')
gio_dep = dependency('gio-2.0', version: '>=2.76')
gobject_dep = dependency('gobject-2.0', version: '>=2.76')
libmm_dep = dependency('modemmanager', version: '>=1.20', required: false)
networkmanager_dep = dependency('nm', version: '>=1.42', required: false)
liquid_dep = dependency('liquid', required: false)

settings_sources = [
  'src/main.c',
  'src/application.c',
  'src/window.c',
  'src/display_page.c',
  'src/sound_page.c',
  'src/network_page.c',
  'src/about_page.c',
]

executable('liquid-settings', settings_sources,
  dependencies: [
    gtk_dep, libadwaita_dep, glib_dep, gio_dep, gobject_dep,
    libmm_dep, networkmanager_dep, liquid_dep
  ],
  install: true,
  install_dir: '/usr/bin'
)

desktop_file = configure_file(
  input: 'data/liquid-settings.desktop.in',
  output: 'liquid-settings.desktop',
  install: true,
  install_dir: '/usr/share/applications'
)