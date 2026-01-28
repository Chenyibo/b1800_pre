#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "expression.h"

// Helper function to allocate and initialize a new node
static ExprNode* create_node(NodeType type) {
    ExprNode* node = malloc(sizeof(ExprNode));
    if (node != NULL) {
        node->type = type;
    }
    return node;
}

// Factory functions for creating expression nodes
ExprNode* create_const(double value) {
    ExprNode* node = create_node(OP_CONST);
    if (node != NULL) {
        node->value = value;
    }
    return node;
}

ExprNode* create_var(int var_index) {
    ExprNode* node = create_node(OP_VAR);
    if (node != NULL) {
        node->var_index = var_index;
    }
    return node;
}

ExprNode* create_add(ExprNode *left, ExprNode *right) {
    ExprNode* node = create_node(OP_ADD);
    if (node != NULL) {
        node->binary.left = left;
        node->binary.right = right;
    }
    return node;
}

ExprNode* create_sub(ExprNode *left, ExprNode *right) {
    ExprNode* node = create_node(OP_SUB);
    if (node != NULL) {
        node->binary.left = left;
        node->binary.right = right;
    }
    return node;
}

ExprNode* create_mul(ExprNode *left, ExprNode *right) {
    ExprNode* node = create_node(OP_MUL);
    if (node != NULL) {
        node->binary.left = left;
        node->binary.right = right;
    }
    return node;
}

ExprNode* create_div(ExprNode *left, ExprNode *right) {
    ExprNode* node = create_node(OP_DIV);
    if (node != NULL) {
        node->binary.left = left;
        node->binary.right = right;
    }
    return node;
}

ExprNode* create_neg(ExprNode *child) {
    ExprNode* node = create_node(OP_NEG);
    if (node != NULL) {
        node->child = child;
    }
    return node;
}

ExprNode* create_pow(ExprNode *left, ExprNode *right) {
    ExprNode* node = create_node(OP_POW);
    if (node != NULL) {
        node->binary.left = left;
        node->binary.right = right;
    }
    return node;
}

ExprNode* create_sin(ExprNode *child) {
    ExprNode* node = create_node(OP_SIN);
    if (node != NULL) {
        node->child = child;
    }
    return node;
}

ExprNode* create_cos(ExprNode *child) {
    ExprNode* node = create_node(OP_COS);
    if (node != NULL) {
        node->child = child;
    }
    return node;
}

ExprNode* create_exp(ExprNode *child) {
    ExprNode* node = create_node(OP_EXP);
    if (node != NULL) {
        node->child = child;
    }
    return node;
}

ExprNode* create_log(ExprNode *child) {
    ExprNode* node = create_node(OP_LOG);
    if (node != NULL) {
        node->child = child;
    }
    return node;
}

double eval_expr(const ExprNode *node, const double *vars)
{
    if (!node)
    {
        return 0.0; // Handle null nodes gracefully
    }

    switch (node->type)
    {
    case OP_CONST:
        return node->value;
    case OP_VAR:
        return vars[node->var_index];
    case OP_ADD:
        return eval_expr(node->binary.left, vars) + eval_expr(node->binary.right, vars);
    case OP_SUB:
        return eval_expr(node->binary.left, vars) - eval_expr(node->binary.right, vars);
    case OP_MUL:
        return eval_expr(node->binary.left, vars) * eval_expr(node->binary.right, vars);
    case OP_DIV:
    {
        double right = eval_expr(node->binary.right, vars);
        if (right == 0.0)
        {
            // Handle division by zero
            return NAN; // or some error value
        }
        return eval_expr(node->binary.left, vars) / right;
    }
    case OP_NEG:
        return -eval_expr(node->child, vars);
    case OP_POW:
        return pow(eval_expr(node->binary.left, vars), eval_expr(node->binary.right, vars));
    case OP_SIN:
        return sin(eval_expr(node->child, vars));
    case OP_COS:
        return cos(eval_expr(node->child, vars));
    case OP_EXP:
        return exp(eval_expr(node->child, vars));
    case OP_LOG:
    {
        double value = eval_expr(node->child, vars);
        if (value <= 0.0)
        {
            // Handle log of non-positive values
            return NAN; // or some error value
        }
        return log(value);
    }
    default:
        return 0.0; // Unknown operation
    }
}

void free_expr(ExprNode *node)
{
    if (!node)
        return;

    switch (node->type)
    {
    case OP_CONST:
    case OP_VAR:
        // No dynamic memory to free for these types
        break;
    case OP_ADD:
    case OP_SUB:
    case OP_MUL:
    case OP_DIV:
    case OP_POW:
        free_expr(node->binary.left);
        free_expr(node->binary.right);
        break;
    case OP_NEG:
    case OP_SIN:
    case OP_COS:
    case OP_EXP:
    case OP_LOG:
        free_expr(node->child);
        break;
    }
    free(node);
}