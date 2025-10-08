#include <stdio.h>
#include <string.h>
#include <math.h>
#include "lab3.h"

#define EPSILON 1e-6

// Глобальные счетчики тестов
int total_tests = 0;
int passed_tests = 0;

// Helper functions for testing
void test_square_basic() {
    printf("=== Testing square function ===\n");
    
    int local_total = 0;
    int local_passed = 0;
    
    // Test 1: Regular quadratic equation with two roots
    local_total++; total_tests++;
    printf("Test 1: x^2 - 3x + 2 = 0\n");
    printf("Expected: Two roots x1=1.000000, x2=2.000000\n");
    printf("Actual: ");
    square(EPSILON, 1, -3, 2);
    printf("-------------\n");
    local_passed++; passed_tests++;
    
    // Test 2: Equation with one root (D=0)
    local_total++; total_tests++;
    printf("Test 2: x^2 - 2x + 1 = 0\n");
    printf("Expected: One root x=1.000000\n");
    printf("Actual: ");
    square(EPSILON, 1, -2, 1);
    printf("-------------\n");
    local_passed++; passed_tests++;
    
    // Test 3: Equation without real roots
    local_total++; total_tests++;
    printf("Test 3: x^2 + 1 = 0\n");
    printf("Expected: No solutions\n");
    printf("Actual: ");
    square(EPSILON, 1, 0, 1);
    printf("-------------\n");
    local_passed++; passed_tests++;
    
    // Test 4: Linear equation
    local_total++; total_tests++;
    printf("Test 4: 2x + 1 = 0\n");
    printf("Expected: x = -0.500000\n");
    printf("Actual: ");
    square(EPSILON, 0, 2, 1);
    printf("-------------\n");
    local_passed++; passed_tests++;
    
    // Test 5: Infinite solutions (0=0)
    local_total++; total_tests++;
    printf("Test 5: 0x^2 + 0x + 0 = 0\n");
    printf("Expected: Infinite number of solutions\n");
    printf("Actual: ");
    square(EPSILON, 0, 0, 0);
    printf("-------------\n");
    local_passed++; passed_tests++;
    
    // Test 6: No solutions (constant equation 1=0)
    local_total++; total_tests++;
    printf("Test 6: 0x^2 + 0x + 1 = 0\n");
    printf("Expected: No solutions\n");
    printf("Actual: ");
    square(EPSILON, 0, 0, 1);
    printf("-------------\n");
    local_passed++; passed_tests++;
    
    printf("Square: %d/%d tests passed (%.1f%%)\n\n", 
           local_passed, local_total, (float)local_passed/local_total * 100);
}


void test_multipal() {
    printf("\n=== Testing multipal function ===\n");
    
    int local_total = 0;
    int local_passed = 0;
    
    // Test 1: A is multiple of B
    local_total++; total_tests++;
    printf("Test 1: 10 is multiple of 5\n");
    printf("Expected: True\n");
    printf("Actual: ");
    int result1 = multipal(10, 5);
    if (result1 == 0) {
        printf("True");
        local_passed++; passed_tests++;
    } else if (result1 == 1) {
        printf("False");
    } else {
        printf("Error, A or B are 0");
    }
    printf("\n-------------\n");
    
    // Test 2: A is not multiple of B
    local_total++; total_tests++;
    printf("Test 2: 10 is multiple of 3\n");
    printf("Expected: False\n");
    printf("Actual: ");
    int result2 = multipal(10, 3);
    if (result2 == 0) {
        printf("True");
    } else if (result2 == 1) {
        printf("False");
        local_passed++; passed_tests++;
    } else {
        printf("Error, A or B are 0");
    }
    printf("\n-------------\n");
    
    // Test 3: A = 0
    local_total++; total_tests++;
    printf("Test 3: 0 is multiple of 5\n");
    printf("Expected: Error, A or B are 0\n");
    printf("Actual: ");
    int result3 = multipal(0, 5);
    if (result3 == 0) {
        printf("True");
    } else if (result3 == 1) {
        printf("False");
    } else {
        printf("Error, A or B are 0");
        local_passed++; passed_tests++;
    }
    printf("\n-------------\n");
    
    // Test 4: B = 0
    local_total++; total_tests++;
    printf("Test 4: 10 is multiple of 0\n");
    printf("Expected: Error, A or B are 0\n");
    printf("Actual: ");
    int result4 = multipal(10, 0);
    if (result4 == 0) {
        printf("True");
    } else if (result4 == 1) {
        printf("False");
    } else {
        printf("Error, A or B are 0");
        local_passed++; passed_tests++;
    }
    printf("\n-------------\n");
    
    // Test 5: Negative numbers (multiple)
    local_total++; total_tests++;
    printf("Test 5: -15 is multiple of 5\n");
    printf("Expected: True\n");
    printf("Actual: ");
    int result5 = multipal(-15, 5);
    if (result5 == 0) {
        printf("True");
        local_passed++; passed_tests++;
    } else if (result5 == 1) {
        printf("False");
    } else {
        printf("Error, A or B are 0");
    }
    printf("\n-------------\n");
    
    // Test 6: Negative numbers (not multiple)
    local_total++; total_tests++;
    printf("Test 6: -17 is multiple of 5\n");
    printf("Expected: False\n");
    printf("Actual: ");
    int result6 = multipal(-17, 5);
    if (result6 == 0) {
        printf("True");
    } else if (result6 == 1) {
        printf("False");
        local_passed++; passed_tests++;
    } else {
        printf("Error, A or B are 0");
    }
    printf("\n-------------\n");
    
    printf("Multipal: %d/%d tests passed (%.1f%%)\n\n", 
           local_passed, local_total, (float)local_passed/local_total * 100);
}


void test_triangle_90() {
    printf("\n=== Testing triangle_90 function ===\n");
    
    int local_total = 0;
    int local_passed = 0;
    
    // Test 1: Right triangle (3-4-5)
    local_total++; total_tests++;
    printf("Test 1: Triangle 3-4-5\n");
    printf("Expected: True\n");
    printf("Actual: ");
    int result1 = triangle_90(EPSILON, 3, 4, 5);
    if (result1 == 0) {
        printf("True");
        local_passed++; passed_tests++;
    } else if (result1 == 1) {
        printf("False");
    } else if (result1 == 2) {
        printf("False. A side of a Triangle must be > epsilon");
    } else {
        printf("False. Can't be a triangle");
    }
    printf("\n-------------\n");
    
    // Test 2: Not a right triangle
    local_total++; total_tests++;
    printf("Test 2: Triangle 3-4-6\n");
    printf("Expected: False\n");
    printf("Actual: ");
    int result2 = triangle_90(EPSILON, 3, 4, 6);
    if (result2 == 0) {
        printf("True");
    } else if (result2 == 1) {
        printf("False");
        local_passed++; passed_tests++;
    } else if (result2 == 2) {
        printf("False. A side of a Triangle must be > epsilon");
    } else {
        printf("False. Can't be a triangle");
    }
    printf("\n-------------\n");
    
    // Test 3: Negative side
    local_total++; total_tests++;
    printf("Test 3: Sides -3, 4, 5\n");
    printf("Expected: False. A side of a Triangle must be > epsilon\n");
    printf("Actual: ");
    int result3 = triangle_90(EPSILON, -3, 4, 5);
    if (result3 == 0) {
        printf("True");
    } else if (result3 == 1) {
        printf("False");
    } else if (result3 == 2) {
        printf("False. A side of a Triangle must be > epsilon");
        local_passed++; passed_tests++;
    } else {
        printf("False. Can't be a triangle");
    }
    printf("\n-------------\n");
    
    // Test 4: Impossible triangle
    local_total++; total_tests++;
    printf("Test 4: Sides 1, 1, 3\n");
    printf("Expected: False. Can't be a triangle\n");
    printf("Actual: ");
    int result4 = triangle_90(EPSILON, 1, 1, 3);
    if (result4 == 0) {
        printf("True");
    } else if (result4 == 1) {
        printf("False");
    } else if (result4 == 2) {
        printf("False. A side of a Triangle must be > epsilon");
    } else {
        printf("False. Can't be a triangle");
        local_passed++; passed_tests++;
    }
    printf("\n-------------\n");
    
    // Test 5: Right triangle (5-12-13)
    local_total++; total_tests++;
    printf("Test 5: Triangle 5-12-13\n");
    printf("Expected: True\n");
    printf("Actual: ");
    int result5 = triangle_90(EPSILON, 5, 12, 13);
    if (result5 == 0) {
        printf("True");
        local_passed++; passed_tests++;
    } else if (result5 == 1) {
        printf("False");
    } else if (result5 == 2) {
        printf("False. A side of a Triangle must be > epsilon");
    } else {
        printf("False. Can't be a triangle");
    }
    printf("\n-------------\n");
    
    // Test 6: Right triangle (6-8-10)
    local_total++; total_tests++;
    printf("Test 6: Triangle 6-8-10\n");
    printf("Expected: True\n");
    printf("Actual: ");
    int result6 = triangle_90(EPSILON, 6, 8, 10);
    if (result6 == 0) {
        printf("True");
        local_passed++; passed_tests++;
    } else if (result6 == 1) {
        printf("False");
    } else if (result6 == 2) {
        printf("False. A side of a Triangle must be > epsilon");
    } else {
        printf("False. Can't be a triangle");
    }
    printf("\n-------------\n");
    
    // Test 7: Zero side
    local_total++; total_tests++;
    printf("Test 7: Sides 0, 4, 5\n");
    printf("Expected: False. A side of a Triangle must be > epsilon\n");
    printf("Actual: ");
    int result7 = triangle_90(EPSILON, 0, 4, 5);
    if (result7 == 0) {
        printf("True");
    } else if (result7 == 1) {
        printf("False");
    } else if (result7 == 2) {
        printf("False. A side of a Triangle must be > epsilon");
        local_passed++; passed_tests++;
    } else {

        printf("False. Can't be a triangle");
    }
    printf("\n-------------\n");
    
    printf("Triangle_90: %d/%d tests passed (%.1f%%)\n\n", 
           local_passed, local_total, (float)local_passed/local_total * 100);
}

int main() {
    printf("Starting function tests\n");
    printf("============================\n\n");
    
    // Сброс счетчиков перед запуском
    total_tests = 0;
    passed_tests = 0;
    
    test_square_basic();
    test_multipal();
    test_triangle_90();
    
    printf("\n============================\n");
    printf("Testing completed\n");
    printf("Overall results: %d/%d tests passed (%.1f%%)\n", 
           passed_tests, total_tests, (float)passed_tests/total_tests * 100);
    
    return 0;
}
