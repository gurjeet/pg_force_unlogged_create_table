# pg_force_unlogged_create_table

pg_force_unlogged_create_table is a PostgreSQL extension that forces
CREATE TABLE and CREATE TABLE AS to create UNLOGGED tables. It does not
change CREATE TEMP TABLE or CREATE UNLOGGED TABLE, and it does not affect
CREATE MATERIALIZED VIEW.

## Build and install

Build and install like any other contrib module:

```
cd contrib/pg_force_unlogged_create_table
make
make install
```

## Usage

Enable the extension for the current session:

```
CREATE EXTENSION pg_force_unlogged_create_table;
```

For cluster wide behavior, load it at server start:

```
shared_preload_libraries = 'pg_force_unlogged_create_table'
```

Then reload or restart the server. Only statements executed after the
library is loaded are affected.

## Notes

- The extension works by installing a ProcessUtility hook that updates
  the table relpersistence in the parse tree.
- The extension does not add SQL functions or types.

## Uninstall

```
DROP EXTENSION pg_force_unlogged_create_table;
```
