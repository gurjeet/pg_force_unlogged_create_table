/* contrib/pg_force_unlogged_create_table/pg_force_unlogged_create_table--1.0.sql */

-- complain if script is sourced in psql, rather than via CREATE EXTENSION
\echo Use "CREATE EXTENSION pg_force_unlogged_create_table" to load this file. \quit

-- Load the library in this session so the hook is active immediately.
LOAD 'pg_force_unlogged_create_table';
