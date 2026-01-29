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

// Factory functions for creating expression nodes
ExprNode* create_const(double value);
ExprNode* create_var(int var_index);
ExprNode* create_add(ExprNode *left, ExprNode *right);
ExprNode* create_sub(ExprNode *left, ExprNode *right);
ExprNode* create_mul(ExprNode *left, ExprNode *right);
ExprNode* create_div(ExprNode *left, ExprNode *right);
ExprNode* create_neg(ExprNode *child);
ExprNode* create_pow(ExprNode *left, ExprNode *right);
ExprNode* create_sin(ExprNode *child);
ExprNode* create_cos(ExprNode *child);
ExprNode* create_exp(ExprNode *child);
ExprNode* create_log(ExprNode *child);

// Evaluation
double eval_expr(const ExprNode *node, const double *vars);

// Differentiation
ExprNode* partial_diff(const ExprNode *node, int var_index);

// Memory management
void free_expr(ExprNode *node);

#endif