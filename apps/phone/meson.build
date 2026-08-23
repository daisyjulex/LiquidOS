project('liquid-phone', 'c',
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
libofono_dep = dependency('ofono', required: false)
sqlite_dep = dependency('sqlite3', required: false)
liquid_dep = dependency('liquid', required: false)

phone_sources = [
  'src/main.c',
  'src/application.c',
  'src/window.c',
  'src/dialer.c',
  'src/call_ui.c',
  'src/call_log.c',
  'src/contacts_model.c',
  'src/modem_manager.c',
  'src/settings.c',
]

executable('liquid-phone', phone_sources,
  dependencies: [
    gtk_dep, libadwaita_dep, glib_dep, gio_dep, gobject_dep,
    libmm_dep, libofono_dep, sqlite_dep, liquid_dep
  ],
  install: true,
  install_dir: '/usr/bin'
)

desktop_file = configure_file(
  input: 'data/liquid-phone.desktop.in',
  output: 'liquid-phone.desktop',
  install: true,
  install_dir: '/usr/share/applications'
)

appdata_file = configure_file(
  input: 'data/liquid-phone.appdata.xml.in',
  output: 'liquid-phone.appdata.xml',
  install: true,
  install_dir: '/usr/share/metainfo'
)

i18n = import('i18n')
i18n.gettext('liquid-phone', preset: 'glib')