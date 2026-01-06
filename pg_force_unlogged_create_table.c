/*-------------------------------------------------------------------------
 *
 * pg_force_unlogged_create_table.c
 *
 * Force CREATE TABLE statements to use UNLOGGED tables.
 *
 * Copyright (c) 2024, PostgreSQL Global Development Group
 *
 * IDENTIFICATION
 *		contrib/pg_force_unlogged_create_table/pg_force_unlogged_create_table.c
 *
 *-------------------------------------------------------------------------
 */
#include "postgres.h"

#include "catalog/pg_class.h"
#include "nodes/parsenodes.h"
#include "tcop/utility.h"

PG_MODULE_MAGIC;

static ProcessUtility_hook_type prev_ProcessUtility = NULL;

static void force_unlogged_on_rangevar(RangeVar *relation);
static void force_unlogged_on_create_stmt(CreateStmt *stmt);
static void force_unlogged_on_create_table_as(CreateTableAsStmt *stmt);
static void pg_force_unlogged_ProcessUtility(PlannedStmt *pstmt,
											 const char *queryString,
											 bool readOnlyTree,
											 ProcessUtilityContext context,
											 ParamListInfo params,
											 QueryEnvironment *queryEnv,
											 DestReceiver *dest,
											 QueryCompletion *qc);

void
_PG_init(void)
{
	prev_ProcessUtility = ProcessUtility_hook;
	ProcessUtility_hook = pg_force_unlogged_ProcessUtility;
}

void
_PG_fini(void)
{
	ProcessUtility_hook = prev_ProcessUtility;
}

static void
force_unlogged_on_rangevar(RangeVar *relation)
{
	if (relation == NULL)
		return;

	if (relation->relpersistence == RELPERSISTENCE_TEMP ||
		relation->relpersistence == RELPERSISTENCE_UNLOGGED)
		return;

	relation->relpersistence = RELPERSISTENCE_UNLOGGED;
	ereport(NOTICE,
			(errmsg("CREATE TABLE command modified to add UNLOGGED")));
}

static void
force_unlogged_on_create_stmt(CreateStmt *stmt)
{
	if (stmt == NULL)
		return;

	force_unlogged_on_rangevar(stmt->relation);
}

static void
force_unlogged_on_create_table_as(CreateTableAsStmt *stmt)
{
	if (stmt == NULL)
		return;

	if (stmt->objtype != OBJECT_TABLE)
		return;

	if (stmt->into == NULL)
		return;

	force_unlogged_on_rangevar(stmt->into->rel);
}

static void
pg_force_unlogged_ProcessUtility(PlannedStmt *pstmt,
								 const char *queryString,
								 bool readOnlyTree,
								 ProcessUtilityContext context,
								 ParamListInfo params,
								 QueryEnvironment *queryEnv,
								 DestReceiver *dest,
								 QueryCompletion *qc)
{
	Node *parsetree = pstmt->utilityStmt;

	if (parsetree != NULL)
	{
		switch (nodeTag(parsetree))
		{
			case T_CreateStmt:
				force_unlogged_on_create_stmt((CreateStmt *) parsetree);
				break;
			case T_CreateTableAsStmt:
				force_unlogged_on_create_table_as((CreateTableAsStmt *) parsetree);
				break;
			default:
				break;
		}
	}

	if (prev_ProcessUtility)
		prev_ProcessUtility(pstmt, queryString, readOnlyTree, context, params,
							queryEnv, dest, qc);
	else
		standard_ProcessUtility(pstmt, queryString, readOnlyTree, context, params,
								queryEnv, dest, qc);
}
