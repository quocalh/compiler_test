#include "stmt.h"

#include "../misc/misc.h"


void stmt_debug_dispatch(Status* status, void* stmt, 
    int indent)
{
    StmtType type = AS(Stmt*, stmt)->type;
    switch(type)
    {
        case STMT:
            stmt_debug_stmt(status, stmt, indent);
            break;

        case PRINT_STMT:
            stmt_debug_print_stmt(status, stmt, indent);
            break;

        case BLOCK_STMT:
            stmt_debug_block_stmt(status, stmt, indent);
            break;

        case IF_STMT:
            stmt_debug_if_stmt(status, stmt, indent);
            break;
        
        case WHILE_STMT:
            stmt_debug_while_stmt(status, stmt, indent);
            break;
        
        case FOR_STMT:
            stmt_debug_for_stmt(status, stmt, indent);
            break;

        case VARDECL_STMT:
            stmt_debug_var_declare_stmt(status, stmt, indent);
            break;

        default:
            SET_STATUS(status, AST_STMT_UNKNOWN_STMT_TYPE, 
                "found an unknown stmt type (enum id: %d).", type);
            break;
    }
}

void stmt_debug_stmt(Status* status, Stmt* stmt, 
    int indent)
{
    PRINT_TABS(indent); printf("STMT:\n");

    indent++;
    expr_debug_dispatch(status, stmt->expression, indent);
    indent--;
}

void stmt_debug_print_stmt(Status* status, PrintStmt* print_stmt, 
    int indent)
{
    PRINT_TABS(indent); printf("PRINT:\n");

    indent++;
    expr_debug_dispatch(status, print_stmt->expression, indent);
    indent--;
}

void stmt_debug_block_stmt(Status* status, BlockStmt* block_stmt, 
    int indent)
{
    PRINT_TABS(indent); printf("BLOCK\n");
    PRINT_TABS(indent); printf("{\n");
    indent++;
    Stmt** stmts = (Stmt**)block_stmt->head;
    for (int i = 0; i < block_stmt->length; i++)
    {
        Stmt* stmt = stmts[i];
        stmt_debug_dispatch(status, stmt, indent);
        if (!STATUS_OK(status)) return;
    }
    indent--;
    PRINT_TABS(indent); printf("}\n");
}

void stmt_debug_if_stmt(Status* status, IfStmt* stmt, int indent)
{
    PRINT_TABS(indent); printf("IF COND: \n");
    indent++;
    expr_debug_dispatch(status, stmt->cond, indent);
    indent--;

    PRINT_TABS(indent); printf("THEN: \n");
    indent++;
    stmt_debug_dispatch(status, stmt->then_brnch, indent);
    indent--;

    if (stmt->else_brnch)
    {
        PRINT_TABS(indent); printf("ELSE: \n");
        indent++;
        stmt_debug_dispatch(status, stmt->else_brnch, indent);
        indent--;
    }
}

void stmt_debug_var_declare_stmt(Status* status, VarDeclareStmt* var_declare_stmt, 
    int indent)
{
    PRINT_TABS(indent); printf("VAR DECL: %s\n", var_declare_stmt->name);

    PRINT_TABS(indent); printf("INITIALIZER: \n");
    indent++;

    Expr* initializer = var_declare_stmt->initializer;
    if (!initializer)
    {
        PRINT_TABS(indent);printf("NULL*\n");
    }
    else
        expr_debug_dispatch(status, initializer, indent);
    indent--;
}

void stmt_debug_while_stmt(Status* status, WhileStmt* while_stmt, 
    int indent)
{
    PRINT_TABS(indent); printf("WHILE\n");
    PRINT_TABS(indent); printf("COND: \n");

    indent++;
    expr_debug_dispatch(status, while_stmt->cond, indent);
    indent--;

    PRINT_TABS(indent); printf("BODY: \n");
    if (while_stmt->body)
    {
        indent++;
        stmt_debug_dispatch(status, while_stmt->body, indent);
        indent--;
    }
    else 
    {
        indent++;
        printf("NULL\n");
        indent--;
    }
}

void stmt_debug_for_stmt(Status* status, ForStmt* for_stmt, 
    int indent)
{    
    PRINT_TABS(indent); printf("FOR\n");

    PRINT_TABS(indent); printf("INITIALIZER: \n");
    if (for_stmt->initializer)
    {
        indent++;
        stmt_debug_dispatch(status, for_stmt->initializer, indent);
        indent--;
    }

    PRINT_TABS(indent); printf("COND: \n");
    if (for_stmt->cond)
    {
        indent++;
        expr_debug_dispatch(status, for_stmt->cond, indent);
        indent--;
    }

    PRINT_TABS(indent); printf("UPDATE: \n");
    if (for_stmt->update)
    {
        indent++;
        expr_debug_dispatch(status, for_stmt->update, indent);
        indent--;
    }

    PRINT_TABS(indent); printf("BODY: \n");
    if (for_stmt->body)
    {
        indent++;
        stmt_debug_dispatch(status, for_stmt->body, indent);
        indent--;
    }
    else 
    {
        indent++;
        PRINT_TABS(indent); printf("NULL\n");
        indent--;
    }

}