project(
  'msl',
  'c',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : [
    'c_std=c99',
    'warning_level=3',
  ],
)

deps = [
]

sources = [
  'src/str.c',
  'src/priv/misc.c',
]

inc_dirs = include_directories('include')

lib = library(
  'msl',
  sources,
  install : true,
  include_directories : inc_dirs,
  dependencies : deps,
)

# Make this library usable as a Meson subproject.
msl_dep = declare_dependency(
  include_directories : inc_dirs,
  dependencies : deps,
  link_with : lib,
)
meson.override_dependency('msl', msl_dep)

pkg_mod = import('pkgconfig')
pkg_mod.generate(
  lib,
  description : 'Meson sample project.',
  subdirs : 'msl',
)

unity_dep = dependency('unity', fallback : ['unity'])

test_deps = [
  msl_dep,
  unity_dep,
]

test_exe = executable(
  'vec_test',
  'test/vec_test.c',
  dependencies : deps + test_deps,
  link_with : lib,
)
test('msl_vec', test_exe)
