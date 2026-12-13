#ifndef PARSER_STMT_H
#define PARSER_STMT_H

#include "../misc/error.h"
#include "parser.h"
#include "../ast/expr.h"
#include "../ast/stmt.h"

#define PARSE_CONSUME_TOKEN(status, parser, expected, errcode, message, ...) \
    do { \
        Token* token = parser_peek_token(status, parser, parser->current);\
        if (!STATUS_OK(status)){ \
            if ((status)->code == INDEX_ERROR){ \
                CLEAR_STATUS(status); \
                SET_STATUS(status, errcode, message __VA_OPT__(,) __VA_ARGS__); \
            } \
            return NULL; \
        } \
        \
        if (token->type != expected){ \
            SET_STATUS(status, errcode, message __VA_OPT__(,) __VA_ARGS__); \
            return NULL; \
        } \
        (parser)->current++; \
    } while(0)

Stmt* parser_arena_stmt_allocate_stmt(Status* status, Parser* parser, 
    Expr* expr);
PrintStmt* parser_arena_stmt_allocate_print_stmt(Status* status, Parser* parser, 
    Expr* expr);
BlockStmt* parser_arena_stmt_allocate_block_stmt(Status* status, Parser* parser, 
    size_t length, Stmt* head);
IfStmt* parser_arena_stmt_allocate_if_stmt(Status* status, Parser* parser, 
    Expr* cond, Stmt* then_brnch, Stmt* else_brnch);
WhileStmt* parser_arena_stmt_allocate_while_stmt(Status* status, Parser* parser, 
    Expr* cond, Stmt* body);
ForStmt* parser_arena_stmt_allocate_for_stmt(Status* status, Parser* parser, 
    Stmt* init, Expr* cond, Expr* update, Stmt* body);
VarDeclareStmt* parser_arena_stmt_allocate_vardecl_stmt(Status* status, Parser* parser, 
    const char* name, Expr* initializer);
FunctionDeclareStmt* parser_arena_stmt_allocate_funcdecl_stmt(Status* status, Parser* parser, 
    Token* token, Expr** params, size_t param_count, Stmt* body);

// function used by parser_parse
Stmt* parser_parse_statement(Status* status, Parser* parser);
Stmt* parser_parse_declaration(Status* status, Parser* parser);

// build the statement tree
Stmt* parser_stmt(Status* status, Parser* parser);
PrintStmt* parser_print_stmt(Status* status, Parser* parser);
BlockStmt* parser_block_stmt(Status* staus, Parser* parser);
IfStmt* parser_if_stmt(Status* status, Parser* parser);
WhileStmt* parser_while_stmt(Status* status, Parser* parser);
ForStmt* parser_for_stmt(Status* status, Parser* parser);
VarDeclareStmt* parser_vardecl_stmt(Status* status, Parser* parser);
FunctionDeclareStmt* parser_funcdecl_stmt(Status* status, Parser* parser);

#endif