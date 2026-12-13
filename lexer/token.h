#ifndef TOKEN
#define TOKEN

#define TOKEN_STRINGIFY(type) #type

typedef enum
{
    // single-char
    LEFT_PAREN, RIGHT_PAREN, 
    LEFT_BRACE, RIGHT_BRACE, 
    LEFT_BRACKET, RIGHT_BRACKET,

    PLUS, SIGN, STAR, SLASH, REMAINDER,
    OR, AND,

    SEMICOLON,
    COMA,
    DOT,

    // value type (we need a value evaluator tree before dealing with evaluating values)
    INT, DOUBLE,
    STRING, 
    TRUE, FALSE, 
    NIL,
    IDENTIFIER, 
    // for grouping
    // TOKEN_EXPRESSION,
    
    // multi-char
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,
    EQUAL, EQUAL_EQUAL,
    BANG, BANG_EQUAL,

    // keywords
    FUNCTION,
    RETURN,
    VAR,
    FOR, WHILE, 
    IF, ELSE, 
    END_OF_FILE,

    // mnemonics
    PRINT,
    END_LINE,
    TOKEN_TYPE_COUNT,
} TokenType; 

typedef struct
{
    TokenType type;
    char* lexeme;
    int line;
} Token;
// designing phase

#endif