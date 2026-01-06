# contrib/pg_force_unlogged_create_table/Makefile

MODULE_big = pg_force_unlogged_create_table
OBJS = \
	$(WIN32RES) \
	pg_force_unlogged_create_table.o

EXTENSION = pg_force_unlogged_create_table
DATA = pg_force_unlogged_create_table--1.0.sql
PGFILEDESC = "pg_force_unlogged_create_table - force CREATE TABLE to UNLOGGED"

ifdef USE_PGXS
PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)
else
subdir = contrib/pg_force_unlogged_create_table
top_builddir = ../..
include $(top_builddir)/src/Makefile.global
include $(top_srcdir)/contrib/contrib-global.mk
endif
