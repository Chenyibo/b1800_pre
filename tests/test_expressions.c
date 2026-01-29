#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../include/expression.h"

// Helper function to compare floating point numbers with tolerance
int float_equal(double a, double b, double epsilon) {
    return fabs(a - b) < epsilon;
}

void test_create_const() {
    printf("Testing create_const...\n");
    ExprNode* node = create_const(5.0);
    assert(node != NULL);
    assert(node->type == OP_CONST);
    assert(node->value == 5.0);
    printf("create_const passed!\n\n");
    free_expr(node);
}

void test_create_var() {
    printf("Testing create_var...\n");
    ExprNode* node = create_var(0);
    assert(node != NULL);
    assert(node->type == OP_VAR);
    assert(node->var_index == 0);
    printf("create_var passed!\n\n");
    free_expr(node);
}

void test_eval_const() {
    printf("Testing eval_const...\n");
    ExprNode* expr = create_const(42.0);
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(result == 42.0);
    printf("eval_const passed! Result: %.2f\n\n", result);
    free_expr(expr);
}

void test_eval_var() {
    printf("Testing eval_var...\n");
    ExprNode* expr = create_var(0);
    double vars[] = {3.14};
    double result = eval_expr(expr, vars);
    assert(result == 3.14);
    printf("eval_var passed! Result: %.2f\n\n", result);
    free_expr(expr);
    
    // Test with second variable
    ExprNode* expr2 = create_var(1);
    double vars2[] = {1.0, 2.5};
    double result2 = eval_expr(expr2, vars2);
    assert(result2 == 2.5);
    printf("eval_var with second variable passed! Result: %.2f\n\n", result2);
    free_expr(expr2);
}

void test_eval_add() {
    printf("Testing eval_add...\n");
    ExprNode* left = create_const(5.0);
    ExprNode* right = create_const(3.0);
    ExprNode* expr = create_add(left, right);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(result == 8.0);
    printf("eval_add passed! 5.0 + 3.0 = %.2f\n\n", result);
    free_expr(expr);
}

void test_eval_sub() {
    printf("Testing eval_sub...\n");
    ExprNode* left = create_const(10.0);
    ExprNode* right = create_const(4.0);
    ExprNode* expr = create_sub(left, right);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(result == 6.0);
    printf("eval_sub passed! 10.0 - 4.0 = %.2f\n\n", result);
    free_expr(expr);
}

void test_eval_mul() {
    printf("Testing eval_mul...\n");
    ExprNode* left = create_const(6.0);
    ExprNode* right = create_const(7.0);
    ExprNode* expr = create_mul(left, right);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(result == 42.0);
    printf("eval_mul passed! 6.0 * 7.0 = %.2f\n\n", result);
    free_expr(expr);
}

void test_eval_div() {
    printf("Testing eval_div...\n");
    ExprNode* left = create_const(15.0);
    ExprNode* right = create_const(3.0);
    ExprNode* expr = create_div(left, right);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(result == 5.0);
    printf("eval_div passed! 15.0 / 3.0 = %.2f\n\n", result);
    free_expr(expr);
}

void test_eval_neg() {
    printf("Testing eval_neg...\n");
    ExprNode* child = create_const(12.5);
    ExprNode* expr = create_neg(child);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(result == -12.5);
    printf("eval_neg passed! -(12.5) = %.2f\n\n", result);
    free_expr(expr);
}

void test_eval_pow() {
    printf("Testing eval_pow...\n");
    ExprNode* base = create_const(2.0);
    ExprNode* exponent = create_const(3.0);
    ExprNode* expr = create_pow(base, exponent);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(result == 8.0); // 2^3 = 8
    printf("eval_pow passed! 2.0 ^ 3.0 = %.2f\n\n", result);
    free_expr(expr);
}

void test_eval_sin() {
    printf("Testing eval_sin...\n");
    ExprNode* child = create_const(M_PI / 2); // sin(pi/2) = 1
    ExprNode* expr = create_sin(child);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(float_equal(result, 1.0, 0.0001));
    printf("eval_sin passed! sin(pi/2) = %.4f\n\n", result);
    free_expr(expr);
}

void test_eval_cos() {
    printf("Testing eval_cos...\n");
    ExprNode* child = create_const(0.0); // cos(0) = 1
    ExprNode* expr = create_cos(child);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(float_equal(result, 1.0, 0.0001));
    printf("eval_cos passed! cos(0) = %.4f\n\n", result);
    free_expr(expr);
}

void test_eval_exp() {
    printf("Testing eval_exp...\n");
    ExprNode* child = create_const(0.0); // exp(0) = 1
    ExprNode* expr = create_exp(child);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(float_equal(result, 1.0, 0.0001));
    printf("eval_exp passed! exp(0) = %.4f\n\n", result);
    free_expr(expr);
}

void test_eval_log() {
    printf("Testing eval_log...\n");
    ExprNode* child = create_const(1.0); // log(1) = 0
    ExprNode* expr = create_log(child);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(float_equal(result, 0.0, 0.0001));
    printf("eval_log passed! log(1) = %.4f\n\n", result);
    free_expr(expr);
}

void test_complex_expression() {
    printf("Testing complex expression: (2*x + 3)^2 where x=4...\n");
    
    // Build expression: (2*x + 3)^2
    ExprNode* two = create_const(2.0);
    ExprNode* x = create_var(0);       // x at index 0
    ExprNode* mult = create_mul(two, x);
    ExprNode* three = create_const(3.0);
    ExprNode* add = create_add(mult, three);
    ExprNode* two_for_power = create_const(2.0);
    ExprNode* expr = create_pow(add, two_for_power);
    
    double vars[] = {4.0};  // x = 4
    double result = eval_expr(expr, vars);
    // Expected: (2*4 + 3)^2 = (8 + 3)^2 = 11^2 = 121
    assert(float_equal(result, 121.0, 0.0001));
    printf("Complex expression passed! (2*4 + 3)^2 = %.2f\n\n", result);
    free_expr(expr);
}

void test_division_by_zero() {
    printf("Testing division by zero handling...\n");
    ExprNode* numerator = create_const(10.0);
    ExprNode* denominator = create_const(0.0);
    ExprNode* expr = create_div(numerator, denominator);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(isnan(result));  // Should return NaN for division by zero
    printf("Division by zero handling passed! Result is NaN\n\n");
    free_expr(expr);
}

void test_log_non_positive() {
    printf("Testing log of non-positive value handling...\n");
    ExprNode* zero_val = create_const(0.0);
    ExprNode* expr = create_log(zero_val);
    
    double vars[] = {0.0};
    double result = eval_expr(expr, vars);
    assert(isnan(result));  // Should return NaN for log of non-positive
    printf("Log of non-positive value handling passed! Result is NaN\n\n");
    free_expr(expr);
}

int main() {
    printf("Running Expression Creation and Evaluation Tests...\n\n");
    
    test_create_const();
    test_create_var();
    
    test_eval_const();
    test_eval_var();
    test_eval_add();
    test_eval_sub();
    test_eval_mul();
    test_eval_div();
    test_eval_neg();
    test_eval_pow();
    test_eval_sin();
    test_eval_cos();
    test_eval_exp();
    test_eval_log();
    test_complex_expression();
    test_division_by_zero();
    test_log_non_positive();
    
    printf("All tests passed successfully!\n");
    
    return 0;
}