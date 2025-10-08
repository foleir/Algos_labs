#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "lab2.h"

long long estimateLimit(int n);
int* sieveEratosphen(int limit, int* counter);

void simple_test() {
    printf("=== Sample Tests ===\n");
    
    int test_cases[][2] = {
        {1, 2},
        {2, 3},
        {3, 5},
        {4, 7},
        {5, 11},
        {6, 13},
        {7, 17},
        {8, 19},
        {9, 23},
        {10, 29},
        {20, 71},
        {30, 113},
        {50, 229},
        {100, 541},
        {10000, 104729},
        {100000, 1299709},
        {1000000, 15485863},
        {10000000, 179424673}
    };
    
    int total_tests = sizeof(test_cases) / sizeof(test_cases[0]);
    int passed = 0;
    
    for (int i = 0; i < total_tests; i++) {
        int n = test_cases[i][0];
        int expected = test_cases[i][1];
        
        int count;
        long long limit = estimateLimit(n);
        int* primes = sieveEratosphen(limit, &count);
        
        if (n <= count) {
            int result = primes[n - 1]; // n-е простое число
            if (result == expected) {
                printf("Test %d: %d = %d\n", n, result, expected);
                passed++;
            } else {
                printf("Test %d: %d != %d (expected)\n", n, result, expected);
            }
        } else {
            printf("Test %d: not completed\n", n);
        }
        
        free(primes);
    }
    
    printf("\nResult: %d/%d Tests complete\n", passed, total_tests);
}

int main() {
    simple_test();
    return 0;
}
