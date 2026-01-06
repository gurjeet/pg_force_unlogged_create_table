# Copyright (c) 2024, PostgreSQL Global Development Group

pg_force_unlogged_create_table_sources = files(
  'pg_force_unlogged_create_table.c',
)

if host_system == 'windows'
  pg_force_unlogged_create_table_sources += rc_lib_gen.process(win32ver_rc, extra_args: [
    '--NAME', 'pg_force_unlogged_create_table',
    '--FILEDESC', 'pg_force_unlogged_create_table - force CREATE TABLE to UNLOGGED',])
endif

pg_force_unlogged_create_table = shared_module('pg_force_unlogged_create_table',
  pg_force_unlogged_create_table_sources,
  kwargs: contrib_mod_args,
)
contrib_targets += pg_force_unlogged_create_table

install_data(
  'pg_force_unlogged_create_table.control',
  'pg_force_unlogged_create_table--1.0.sql',
  kwargs: contrib_data_args,
)
