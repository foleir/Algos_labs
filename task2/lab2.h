#include <stdio.h>
#include <stdlib.h>
#include <math.h>

long long estimateLimit(int n) {
    if (n < 6) return 15;
    double dn = (double)n;
    double limit = dn * (log(dn) + log(log(dn))); // n * (ln n + ln ln n)
    return (long long)(limit + 20); // с запасом 20, чтобы точно покрыть все значения
}

int* sieveEratosphen(int limit, int* counter) {
    int* numbers = (int*)malloc((limit + 1) * sizeof(int)); // +1, чтобы индекс limit тоже был доступен
    for (int i = 2; i <= limit; ++i) { // i = 2, так как 0 и 1 не простые
        numbers[i] = 1; //создали массив с флагом 1
    }
    for (int j = 2; j * j <= limit; ++j) {
        if (numbers[j]) {
            for (int k = j * j; k <= limit; k += j) {
                numbers[k] = 0;
            }
        }
    }
    //Сколько простых нашли 
    *counter = 0;
    for (int i = 2; i <= limit; ++i) {
        if (numbers[i]) {
            (*counter)++;
        } 
    }

    int* primes = (int*)malloc(*counter * sizeof(int));
    int index = 0;
    for(int i = 2; i <= limit; ++i) {
        if (numbers[i]) {
            primes[index++] = i;
        }
    }
    free(numbers);
    return primes;
}


int task() {
    int T;
    scanf("%d", &T);
    if (T <= 0) {
        printf("T must be >= 1");
        return 1;
    }

    int* arr = (int*)malloc(T * sizeof(int));
    int maxNum = 0;

    for (int i = 0; i < T; i++) {
        if (scanf("%d", &arr[i]) != 1 || arr[i] <= 0) {
            printf("n must be > 0");
            free(arr);
            return 1;
        }
        if (arr[i] > maxNum) {
            maxNum = arr[i];
        }
    }
    long long limit = estimateLimit(maxNum);
    int counter; // счетчик для количества получившихся чисел в решето
    int* primes = sieveEratosphen(limit, &counter);
    
    for (int i = 0; i < T; ++i) {
        printf("%d\n", primes[arr[i] - 1]);
    }
    free(arr);
    free(primes);
    return 0;
}