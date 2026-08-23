project('liquid-messages', 'c',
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
libmm_dep = dependency('modemmanager', version: '>=1.20', required: false)
liquid_dep = dependency('liquid', required: false)

messages_sources = [
  'src/main.c',
  'src/application.c',
  'src/window.c',
  'src/conversation_list.c',
  'src/conversation_view.c',
  'src/message_composer.c',
  'src/database.c',
  'src/modem_sms.c',
]

executable('liquid-messages', messages_sources,
  dependencies: [
    gtk_dep, libadwaita_dep, glib_dep, gio_dep, gobject_dep,
    sqlite_dep, libmm_dep, liquid_dep
  ],
  install: true,
  install_dir: '/usr/bin'
)

desktop_file = configure_file(
  input: 'data/liquid-messages.desktop.in',
  output: 'liquid-messages.desktop',
  install: true,
  install_dir: '/usr/share/applications'
)