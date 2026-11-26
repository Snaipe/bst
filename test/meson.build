test_limits = executable('test_limits', ['test_limit_parsing.c', '../bst_limits.c'])

test('test_limits', test_limits)

cram_sh = find_program('cram.sh')

executable('print_limits', ['print_limits.c'])

test('cram tests', cram_sh, args: [meson.current_source_dir()])

test_id_map_bounds = executable('test_id_map_bounds',
    ['test_id_map_bounds.c', '../userns.c'])
test('id maps stop before reading past the last range', test_id_map_bounds)
