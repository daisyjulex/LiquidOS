project('liquidos', 'c',
  version: '0.1.0',
  default_options: [
    'warning_level=2',
    'werror=false',
    'c_std=c11',
    'buildtype=release'
  ])

# Subprojects
subdir('compositor')
subdir('apps/phone')
subdir('apps/contacts')
subdir('apps/messages')
subdir('apps/settings')
subdir('apps/home')

# Installation
install_data('README.md', install_dir: '/usr/share/doc/liquidos')
install_data('docs/*', install_dir: '/usr/share/doc/liquidos')

# Summary
summary = {
  'Compositor': 'liquid-compositor (Wayland, wlroots)',
  'Phone': 'liquid-phone (GTK4, libadwaita)',
  'Contacts': 'liquid-contacts (GTK4, libadwaita)',
  'Messages': 'liquid-messages (GTK4, libadwaita)',
  'Settings': 'liquid-settings (GTK4, libadwaita)',
  'Home': 'liquid-home (GTK4, libadwaita)',
}

foreach key, val : summary
  message(key + ': ' + val)
endforeach