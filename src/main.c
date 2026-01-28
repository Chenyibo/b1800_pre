#include <stdio.h>
#include <math.h>
#include "expression.h"

int main() {
    printf("Function Optimizer - Expression Demo\n\n");
    
    // Example: Create and evaluate the function f(x) = x^2 - 4x + 4
    printf("Creating function: f(x) = x^2 - 4x + 4\n");
    
    // Build expression: x^2 - 4*x + 4
    // Creating separate nodes to avoid sharing
    ExprNode* x = create_var(0);                    // x
    ExprNode* x_squared = create_pow(create_var(0), create_const(2.0));  // x^2 (new x node)
    ExprNode* four = create_const(4.0);
    ExprNode* four_x = create_mul(four, create_var(0));     // 4*x (new x node)
    ExprNode* x_squared_minus_4x = create_sub(x_squared, four_x); // x^2 - 4x
    ExprNode* expr = create_add(x_squared_minus_4x, create_const(4.0)); // x^2 - 4x + 4
    
    // Evaluate at x = 2 (should give minimum value of 0)
    double vars[] = {2.0};
    double result = eval_expr(expr, vars);
    printf("f(2) = %.2f\n", result);
    
    // Evaluate at x = 0
    vars[0] = 0.0;
    result = eval_expr(expr, vars);
    printf("f(0) = %.2f\n", result);
    
    // Evaluate at x = 4
    vars[0] = 4.0;
    result = eval_expr(expr, vars);
    printf("f(4) = %.2f\n", result);
    
    // Free the expression tree
    free_expr(expr);
    
    printf("\nAnother example: g(x) = sin(x) + cos(x)\n");
    
    // Create expression: sin(x) + cos(x)
    ExprNode* x2 = create_var(0);
    ExprNode* sin_x = create_sin(x2);
    ExprNode* cos_x = create_cos(create_var(0)); // New x node
    ExprNode* expr2 = create_add(sin_x, cos_x);
    
    // Evaluate at x = pi/4 (where sin(pi/4) + cos(pi/4) = sqrt(2))
    vars[0] = M_PI / 4;
    result = eval_expr(expr2, vars);
    printf("g(pi/4) = sin(pi/4) + cos(pi/4) = %.4f\n", result);
    printf("Expected value (sqrt(2)): %.4f\n", sqrt(2.0));
    
    // Free the second expression tree
    free_expr(expr2);
    
    return 0;
}