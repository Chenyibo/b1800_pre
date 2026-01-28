// include/expression.h
#ifndef EXPRESSION_H
#define EXPRESSION_H

typedef enum {
    OP_CONST,
    OP_VAR,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_NEG,
    OP_POW,
    OP_SIN,
    OP_COS,
    OP_EXP,
    OP_LOG
} NodeType;

typedef struct ExprNode {
    NodeType type;
    union {
        double value;         // For OP_CONST
        int var_index;        // For OP_VAR: index into variable array
        struct {
            struct ExprNode *left;
            struct ExprNode *right; // For binary ops (add, mul, pow, etc.)
        } binary;
        struct ExprNode *child; // For unary ops (neg, sin, etc.)
    };
} ExprNode;

// Evaluation
double eval_expr(const ExprNode *node, const double *vars);

// Differentiation
ExprNode* partial_diff(const ExprNode *node, int var_index);

// Memory management
void free_expr(ExprNode *node);

#endif