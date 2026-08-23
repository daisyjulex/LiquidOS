project('liquid-contacts', 'c',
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
sqlite_dep = dependency('sqlite3')
folks_dep = dependency('folks', required: false)
evolution_data_server_dep = dependency('ebook-1.2', required: false)
liquid_dep = dependency('liquid', required: false)

contacts_sources = [
  'src/main.c',
  'src/application.c',
  'src/window.c',
  'src/contact_list.c',
  'src/contact_detail.c',
  'src/contact_editor.c',
  'src/database.c',
  'src/search.c',
]

executable('liquid-contacts', contacts_sources,
  dependencies: [
    gtk_dep, libadwaita_dep, glib_dep, gio_dep, gobject_dep,
    sqlite_dep, folks_dep, evolution_data_server_dep, liquid_dep
  ],
  install: true,
  install_dir: '/usr/bin'
)

desktop_file = configure_file(
  input: 'data/liquid-contacts.desktop.in',
  output: 'liquid-contacts.desktop',
  install: true,
  install_dir: '/usr/share/applications'
)