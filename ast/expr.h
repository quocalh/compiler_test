#ifndef EXPRESSION_H
#define EXPRESSION_H

#include "../misc/error.h"
#include "../lexer/token.h"
#include "../misc/vector.h"

#define MAX_ARGUMENT_COUNT 255

typedef enum{
    EXPRESSION,
    MNEMONIC, // LEN, INT, DOUBLE 
    ASSIGN,
    LOGICAL,
    BINARY,
    UNARY,    
    GROUPING,
    POSTFIX,
    CALL,
    LITERAL,
    LIST_LITERAL,
    VARIABLE,

    GET, // propose an existence of a hash map (valuetype, value -> buffer)
} ExpressionType;

// NOTE: the type variable must be on the top
// for the polymorphism to work correctly
typedef struct Expr{
    ExpressionType type;
    struct Expr* expr;
} Expr;

typedef struct{
    ExpressionType type;
    Vector* args;
    const char* mnemonic;
} Mnemonic; 
// same mechanic as block

typedef struct{
    ExpressionType type;
    Expr* callee;
    Token* token; // to pin point the loc
    Expr** args;
    size_t args_count;
} Call;

typedef struct{
    ExpressionType type;
    /*
    kinda useless (or maybe not)

    since the format is a = b; 
    or in a formal form: lvalue = rvalue;
    QUESTION: for now the lvalue_type just 
    exist as a architecture overhead for next update
    
    -> assumme that assign isn't made solely for evaluating variables
    -> but based on the book, it likely to be a false assumption
    (it really does exist, only for variable lookups, maybe)

    by the time advances to classes but still no uses, 
    we can discard this attrib

    for now we can ignore it (11/11/26)
    */
    ExpressionType lvalue_type; 
    const char* _name; // lvalue kinda
    Expr* rvalue;
} Assign;

typedef struct{
    ExpressionType type;
    void* left;
    void* right;
    TokenType op; 
} Binary;

typedef struct{
    ExpressionType type;
    void* expr;
    TokenType op;
} Unary;

typedef struct{
    ExpressionType type;
    Expr* left;
    Expr* right;
    TokenType op;
} Logical;

typedef struct{
    ExpressionType type;
    void* expr;
} Grouping;

typedef struct{
    ExpressionType type;
    Expr* array;
    Expr* index;
} PostFix;

typedef struct{
    ExpressionType type;
    TokenType dtype;
    const char* _lexeme;
} Literal;

// for list creation
typedef struct{
    ExpressionType type;
    Expr* previous;
    Expr* current;
} ListLiteral; 

typedef struct{
    ExpressionType type;
    // ownership? borrow it or manually free it?
    // -> borrow from lexeme, since scanner not gonna be destructed mid prog
    const char* _name;
} Variable;

// creation and destruction are handled by the arena

// debug print
void expr_debug_dispatch(Status* status, Expr* expr, int indent);
void expr_debug_expr(Status* status, Expr* expr, int indent);
void expr_debug_assign(Status* status, Assign* assign, int indent);
void expr_debug_logical(Status* status, Logical* logic, int indent);
void expr_debug_binary(Status* status, Binary* binary, int indent);
void expr_debug_unary(Status* status, Unary* unary, int indent);
void expr_debug_grouping(Status* status, Grouping* grouping, int indent);
void expr_debug_call(Status* status, Call* expr, int indent);
void expr_debug_postfix(Status* status, PostFix* postfix, int indent);
void expr_debug_literal(Status* status, Literal* literal, int indent);
void expr_debug_list_literal(Status* status, ListLiteral* lists_literal, int indent);
void expr_debug_variable(Status* status, Variable* variable, int indent);

#endif