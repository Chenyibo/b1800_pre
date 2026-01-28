# Function Optimizer

## Overview
This program allows users to input a single-variable mathematical function, and it computes the value of the variable that maximizes or minimizes the function. It is designed to help users analyze and optimize mathematical functions efficiently.

## Features
- Accepts user-defined single-variable mathematical functions.
- Finds the maximum or minimum value of the function.
- Provides results with high accuracy.

## How It Works
1. The user inputs a mathematical function (e.g., `x^2 - 4x + 4`).
2. The program uses optimization techniques to find the value of `x` that maximizes or minimizes the function.
3. The result is displayed to the user.

## Requirements
- A C compiler (e.g., GCC).
- Basic knowledge of mathematical functions.

## Installation
1. Navigate to the project directory:
   ```sh
   cd Function-Optimizer
   ```
2. Build the program using the `maklefile`:
    ```sh
    make
    ```

## Usage
1. Run the program
    ```sh
    ./function_optimizer
    ```
2. Enter the mathematical function when prompted
3. View the result showing the optimal value of the function

## Example
Input:
```
Enter the function: x^2 - 4x + 4
```

Output:
```
The minimum value occurs at x = 2
```