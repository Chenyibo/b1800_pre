# Expression Node Factory Functions and Tests

## Overview
This implementation provides a comprehensive set of factory functions for creating various expression node types and extensive tests for expression creation and evaluation.

## Factory Functions Implemented

### Constant Node
- `create_const(double value)` - Creates a constant value node

### Variable Node
- `create_var(int var_index)` - Creates a variable node with specified index

### Binary Operations
- `create_add(ExprNode *left, ExprNode *right)` - Addition operation
- `create_sub(ExprNode *left, ExprNode *right)` - Subtraction operation
- `create_mul(ExprNode *left, ExprNode *right)` - Multiplication operation
- `create_div(ExprNode *left, ExprNode *right)` - Division operation
- `create_pow(ExprNode *left, ExprNode *right)` - Power operation

### Unary Operations
- `create_neg(ExprNode *child)` - Negation operation
- `create_sin(ExprNode *child)` - Sine operation
- `create_cos(ExprNode *child)` - Cosine operation
- `create_exp(ExprNode *child)` - Exponential operation
- `create_log(ExprNode *child)` - Natural logarithm operation

## Key Features
- Proper memory allocation and initialization for each node type
- Support for complex expression trees
- Safe evaluation with error handling for edge cases (division by zero, log of non-positive values)
- Comprehensive memory management with recursive freeing

## Test Coverage
The test suite includes:
- Basic node creation tests
- Evaluation tests for all operation types
- Complex expression evaluation
- Edge case handling (NaN values for invalid operations)
- Memory management verification

## Usage Example
```c
// Create expression: f(x) = x^2 - 4x + 4
ExprNode* x = create_var(0);
ExprNode* x_squared = create_pow(create_var(0), create_const(2.0));
ExprNode* four_x = create_mul(create_const(4.0), create_var(0));
ExprNode* x_squared_minus_4x = create_sub(x_squared, four_x);
ExprNode* expr = create_add(x_squared_minus_4x, create_const(4.0));

// Evaluate at x = 2
double vars[] = {2.0};
double result = eval_expr(expr, vars);  // Result: 0.0

// Free the expression tree
free_expr(expr);
```

## Building and Testing
- Build main program: `make`
- Build and run tests: `make test`
- Clean build files: `make clean`