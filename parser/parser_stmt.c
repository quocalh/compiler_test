#include "parser_stmt.h"
#include "parser_expr.h"
#include "parser.h"
#include <string.h>

// allocate
Stmt* parser_arena_stmt_allocate_stmt(Status* status, Parser* parser, 
    Expr* expr)
{
    Stmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status))
        return NULL;
    
    *stmt = (Stmt){
        .type = STMT,
        .expression = expr, 
    };
    return stmt;
}
    
PrintStmt* parser_arena_stmt_allocate_print_stmt(Status* status, Parser* parser, 
    Expr* expr)
{
    PrintStmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status)) return NULL;
    
    *stmt = (PrintStmt){
        .type = PRINT_STMT,
        .expression = expr,
    };
    return stmt;
}

BlockStmt* parser_arena_stmt_allocate_block_stmt(Status* status, Parser* parser, 
    size_t length, Stmt* head)
{
    BlockStmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status)) return NULL;

    *stmt = (BlockStmt){
        .type = BLOCK_STMT,
        .length = length,
        .head = head
    };
    return stmt;
}

VarDeclareStmt* parser_arena_stmt_allocate_vardecl_stmt(Status* status, Parser* parser, 
    const char* name, Expr* initializer)
{
    VarDeclareStmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status)) return NULL;

    *stmt = (VarDeclareStmt){
        .type = VARDECL_STMT,
        .name = name,
        .initializer = initializer,
    };
    return stmt;
}
FunctionDeclareStmt* parser_arena_stmt_allocate_funcdecl_stmt(Status* status, Parser* parser, 
    Token* token, Expr** params, size_t param_count, Stmt* body)
{
    FunctionDeclareStmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status)) return NULL;

    *stmt = (FunctionDeclareStmt){
        .type = FUNC_DECL_STMT,
        .token = token,
        .params = params,
        .param_count = param_count,
        .body = body,
    };
    return stmt;
}

IfStmt* parser_arena_stmt_allocate_if_stmt(Status* status, Parser* parser, 
    Expr* cond, Stmt* then_brnch, Stmt* else_brnch)
{
    IfStmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status)) return NULL;

    *stmt = (IfStmt){
        .type = IF_STMT,
        .cond = cond,
        .then_brnch = then_brnch,
        .else_brnch = else_brnch
    };
    return stmt;
    
}

WhileStmt* parser_arena_stmt_allocate_while_stmt(Status* status, Parser* parser, 
    Expr* cond, Stmt* body)
{
    WhileStmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status)) return NULL;

    *stmt = (WhileStmt){
        .type = WHILE_STMT,
        .cond = cond,
        .body = body,
    };
    return stmt; 
}

ForStmt* parser_arena_stmt_allocate_for_stmt(Status* status, Parser* parser, 
    Stmt* init, Expr* cond, Expr* update, Stmt* body)
{
    ForStmt* stmt = arena_allocate(status, parser->statement_arena, sizeof(*stmt));
    if (!STATUS_OK(status)) return NULL;

    *stmt = (ForStmt){
        .type = FOR_STMT,
        .initializer = init,
        .cond = cond,
        .update = update,
        .body = body,
    };
    return stmt; 
}

// parser statements
Stmt* parser_stmt(Status* status, Parser* parser)
{
    // consume expression
    Expr* expr = parser_expression(status, parser);
    if (!STATUS_OK(status)) return NULL;

    // consume a semi-colon
    PARSE_CONSUME_TOKEN(status, parser, SEMICOLON, 
        PARSER_PARSE_EXPECT_A_SEMICOLON, "expect a semicolon.");
    
    // create stmt
    Stmt* stmt = parser_arena_stmt_allocate_stmt(status, parser, expr);
    if (!STATUS_OK(status)) return NULL;

    return stmt;
}

PrintStmt* parser_print_stmt(Status* status, Parser* parser)
{
    // skip the PRINT mnemonic
    parser->current++;
    
    // consume expression
    Expr* expr = parser_expression(status, parser);
    if (!STATUS_OK(status)) return NULL;

    // consume a semi-colon
    PARSE_CONSUME_TOKEN(status, parser, SEMICOLON, 
        PARSER_PARSE_EXPECT_A_SEMICOLON, "expect a semicolon.");

    // create stmt
    PrintStmt* stmt = parser_arena_stmt_allocate_print_stmt(status, parser, expr);
    if (!STATUS_OK(status)) return NULL;

    return stmt;
}

BlockStmt* parser_block_stmt(Status* status, Parser* parser)
{
    BlockStmt* stmt = NULL;

    // consume the left brace
    parser->current++;

    Vector* arena_loc_buffer = vector_init(status, sizeof(Stmt*));
    if (!STATUS_OK(status)) return NULL;
    size_t length = 0;
    Stmt* head = NULL;

    Token* token;
    while (true)
    {
        token = parser_peek_token(status, parser, parser->current);
        if (!STATUS_OK(status)) goto EXIT;

        // stop cond
        if (token->type == RIGHT_BRACE || 
            parser->current >= parser->_tokens->length - 1
        ) break;

        Stmt* stmt = parser_parse_declaration(status, parser);
        if (!STATUS_OK(status)) goto EXIT;

        vector_add(status, arena_loc_buffer, &stmt);
        if (!STATUS_OK(status)) goto EXIT;
        length++;
    }
    PARSE_CONSUME_TOKEN(status, parser, RIGHT_BRACE, 
        PARSER_PARSE_EXPECT_CHARACTER, "expect a right brace '}'.");
    

    // create a continous array of Stmt* in arena

    head = (Stmt*)(parser->statement_arena->ptr + 
        parser->statement_arena->current_offset);
    for (size_t i = 0; i < length; i++)
    {
        Stmt* slot = arena_allocate(status, parser->statement_arena, 
            sizeof(Stmt*));
        if (!STATUS_OK(status)) goto EXIT;
        
        memcpy(
            slot, 
            arena_loc_buffer->ptr + sizeof(Stmt*) * i, 
            sizeof(Stmt*)
        );
    }
    
    stmt = parser_arena_stmt_allocate_block_stmt(status, parser, 
        length, head);

    EXIT: 
    vector_destruct(status, arena_loc_buffer);
    return stmt;
}

IfStmt* parser_if_stmt(Status* status, Parser* parser)
{   // if (cond) stmt (else stmt)
    Stmt* else_brnch = NULL;
    Stmt* then_brnch = NULL;

    // consume the if keyword
    parser->current++;

    // consume the left paren
    PARSE_CONSUME_TOKEN(status, parser, LEFT_PAREN, 
        PARSER_PARSE_EXPECT_CHARACTER, "expect a left paren '('.");
    
    // consume an expression
    Expr* cond = parser_expression(status, parser);
    if (!STATUS_OK(status)) return NULL;

    // consume the right paren
    PARSE_CONSUME_TOKEN(status, parser, RIGHT_PAREN, 
        PARSER_PARSE_EXPECT_CHARACTER, "expect a right paren ')'.");
    
    then_brnch = parser_parse_declaration(status, parser);
    if (!STATUS_OK(status)) return NULL;

    // if this is not the end of tokens, then scan the else
    if (parser->current < parser->_tokens->length)
    {
        // consume the else (optional)    
        Token* token = parser_peek_token(status, parser, parser->current);
        if (!STATUS_OK(status)) return NULL;
        if (token->type  == ELSE)
        {
            // consume the else
            parser->current++;

            // consume the else branch
            else_brnch = parser_parse_declaration(status, parser);
            if (!STATUS_OK(status)) return NULL;
        }
    }

    IfStmt* stmt = parser_arena_stmt_allocate_if_stmt(status, parser, 
        cond, then_brnch, else_brnch
    );
    if (!STATUS_OK(status)) return NULL;

    return stmt;
}

WhileStmt* parser_while_stmt(Status* status, Parser* parser)
{
    // while (cond) *body
    // while (cond);

    // consume the while 
    parser->current++;
    
    // consume the left paren
    PARSE_CONSUME_TOKEN(status, parser, LEFT_PAREN, 
        PARSER_PARSE_EXPECT_CHARACTER, "expect a left paren '('.");

    // consume the cond (expr)
    Expr* cond = parser_expression(status, parser);
    if (!STATUS_OK(status)) return NULL;

    // consume the right paren 
    PARSE_CONSUME_TOKEN(status, parser, RIGHT_PAREN, 
        PARSER_PARSE_EXPECT_CHARACTER, "expect a right paren ')'.");
    
    // consume the body
    Stmt* body = NULL;
    if (parser->current < parser->_tokens->length)
    {
        Token* token = parser_peek_token(status, parser, parser->current);
        if (!STATUS_OK(status)) return NULL;

        // if a semi-colon then body == NULL + consume the semicolon
        if (token->type == SEMICOLON) 
        {
            body = NULL; 
            parser->current++;
        }
        else 
        {
            body = parser_parse_declaration(status, parser);
            if (!STATUS_OK(status)) return NULL;
        }
    }
    else
    {
        SET_STATUS(status, WHILE_STMT_MISSING_BODY, "while stmt missing a body.");
        return NULL;
    }
    
    // create the while stmt
    WhileStmt* stmt = parser_arena_stmt_allocate_while_stmt(
        status, parser, cond, body
    );
    if (!STATUS_OK(status)) return NULL;

    return stmt;
}

ForStmt* parser_for_stmt(Status* status, Parser* parser)
{
    // for (int i = i; i < 6; i++) statement
    // for (int i = 0;;);

    Token* token;

    // consume the FOR
    parser->current++;

    // consume the left paren
    PARSE_CONSUME_TOKEN(status, parser, LEFT_PAREN, 
        PARSER_PARSE_EXPECT_CHARACTER, "expect a left paren.");
    
    Stmt* initializer = NULL;

    // consume the statement and the ; 
    // either varecl or expression
    token = parser_peek_token(status, parser, parser->current);
    if (!STATUS_OK(status)) return NULL;

    if (token->type == VAR)
    {
        initializer = (Stmt*)parser_vardecl_stmt(status, parser);
    }
    else
    {
        if (token->type == SEMICOLON)
            parser->current++;
        else 
            initializer = parser_stmt(status, parser);
    }
    if (!STATUS_OK(status)) return NULL;
    
    Expr* cond = NULL;
    token = parser_peek_token(status, parser, parser->current);
    if (!STATUS_OK(status)) return NULL;

    // check if the cond expression exist to be parsed
    if (token->type != SEMICOLON) 
    {
        cond = parser_expression(status, parser);
        if (!STATUS_OK(status)) return NULL;
    }

    // consume the semicolon
    PARSE_CONSUME_TOKEN(status, parser, SEMICOLON, 
        PARSER_PARSE_EXPECT_A_SEMICOLON, "expect a semicolon.");

    Expr* update = NULL;
    token = parser_peek_token(status, parser, parser->current);
    if (!STATUS_OK(status)) return NULL;

    // check whether the update expression exist to be parsed
    if (token->type != RIGHT_PAREN)
    {
        update = parser_expression(status, parser);
        if (!STATUS_OK(status)) return NULL;
    }

    // consume the right paren
    PARSE_CONSUME_TOKEN(status, parser, RIGHT_PAREN, 
        PARSER_PARSE_EXPECT_CHARACTER, "expect a right paren.");
    
    Stmt* body = NULL;

    // consume the body
    if (parser->current < parser->_tokens->length)
    {
        token = parser_peek_token(status, parser, parser->current);
        if (!STATUS_OK(status)) return NULL;

        if (token->type != SEMICOLON)
        {
            body = parser_parse_declaration(status, parser);
        }
        else parser->current++;
    }
    if (!STATUS_OK(status)) return NULL;
    
    ForStmt* stmt = parser_arena_stmt_allocate_for_stmt(status, parser, initializer, 
        cond, update, body);
    if (!STATUS_OK(status)) return NULL;

    return stmt;
}

VarDeclareStmt* parser_vardecl_stmt(Status* status, Parser* parser)
{
    // var a ( = 5);

    // consume the var keyword
    parser->current++;

    // consume the identifier
    Token* token = parser_peek_token(status, parser, parser->current); 
    if (!STATUS_OK(status)) return NULL;
    if (token->type != IDENTIFIER)
    {
        SET_STATUS(status, PARSER_PARSE_EXPECT_CHARACTER, 
            "expect an identifier.");
        return NULL;
    }
    const char* _name = token->lexeme;
    parser->current++;

    Expr* initializer = NULL;

    // check for = (var a '= expr';)
    token = parser_peek_token(status, parser, parser->current); 
    if (!STATUS_OK(status)) return NULL;
    if (token->type == EQUAL)
    {
        parser->current++;
        initializer = parser_expression(status, parser);
        if (!STATUS_OK(status)) return NULL;
    }

    // consume the semicolon
    PARSE_CONSUME_TOKEN(status, parser, SEMICOLON, 
        PARSER_PARSE_EXPECT_A_SEMICOLON, "expect a semicolon.");

    // create stmt
    VarDeclareStmt* stmt = parser_arena_stmt_allocate_vardecl_stmt(status, parser, 
        _name, initializer);
    if (!STATUS_OK(status)) return NULL;

    return stmt;
}