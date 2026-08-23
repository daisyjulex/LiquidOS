project('liquid-home', 'c',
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
liquid_dep = dependency('liquid', required: false)

home_sources = [
  'src/main.c',
  'src/application.c',
  'src/window.c',
  'src/app_grid.c',
  'src/quick_settings.c',
]

executable('liquid-home', home_sources,
  dependencies: [
    gtk_dep, libadwaita_dep, glib_dep, gio_dep, gobject_dep, liquid_dep
  ],
  install: true,
  install_dir: '/usr/bin'
)

desktop_file = configure_file(
  input: 'data/liquid-home.desktop.in',
  output: 'liquid-home.desktop',
  install: true,
  install_dir: '/usr/share/applications'
)