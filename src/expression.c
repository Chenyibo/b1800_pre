#include <stdlib.h>
#include <math.h>
#include "expression.h"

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