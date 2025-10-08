#include <stdio.h>
#include <stdlib.h>

int divs(int x) {
    if (x > 100) {
            printf("No numbers, that multiple %d to 100\n", x);
            return 1;
        }
        for (int i = 1; i <= 100; ++i) {
            if (i % x == 0) {
                printf("%d\n", i);
                return 0;
            }
        }
}


int isPrime(int x) {
    if (x <= 1) {
        printf("%d is not prime or composite", x);
        return -1;
    } else if (x == 2) {
        printf("%d is prime", x);
        return 1;
    } else if (x % 2 == 0) {
        printf("%d is composite", x);
        return 0;
    } else {
        for(int i = 3; i * i <= x; i += 2) {
            if (x % i == 0) {
                printf("%d is composite", x);
                return 0;
            }   
        }
    }
    printf("%d is prime", x);
    return 1;
}

int pows(int x) {
    if (x > 10) {
        printf("х must be <= 10");
        return 1;
    }

    for (int base = 1; base <= 10; ++base) {
        long long prev = 1;
        for (int pow = 1; pow <= x; ++pow) {
            prev *= base;
            printf("%lld ", prev); 
        }
        printf("\n");
    }
    return 0;
}

unsigned long long factorial(int x) {
    if (x < 0) {
        printf("Error. A Number is negative\n");
        return 0; // ошибка
    }

    unsigned long long result = 1;

    for (int i = 2; i <= x; ++i) {
        if (ULLONG_MAX / i < result) { // проверка переполнения
            printf("Error. Overflow occurred\n");
            return 0; // ошибка переполнения
        }
        result *= i;
    }

    return result;
}

void makeHEX(int x) {
    if (x == 0) {
        printf("0\n");
    } else {
        char buf[32];
        sprintf(buf, "%X", x); // записываем в buf строковое представление x в HEX, %X - формат 16-го числа
        for (int i = 0; buf[i] != '\0'; ++i) {
            printf("%c", buf[i]);
            if (buf[i + 1] != '\0') {
                printf(" ");
            }
        }
    }
}

int main(int argc, char** argv) {
    if(argc != 3) {
        printf("Error. Required 3 args");
        return 1;
    }

    int x = atoi(argv[1]);
    char *flag = argv[2];

    switch(flag[1]) {
        case 'h': {
            divs(x);
            break;
        }

        case 'p': {
            isPrime(x);
            break;
        }

        case 's': {
            makeHEX(x);
            break;
        }

        case 'e': {
            pows(x);
            break;
        }

        case 'a': {
            int sum = x * (x + 1) / 2;
            printf("%d", sum);
            break;
        }

        case 'f': {
        unsigned long long res = factorial(x);
        if (res == 0 && x != 0 && x != 1) {
            return 1; 
        }
        printf("Factorial %d equals %llu\n", x, res);
        break;
        }

        default:
            printf("Undefined flag: %s\n", flag);
            return 1;
    }
    return 0;
}

// tests

// 25 -h
// 101 -h
// 7 -p
// 9 -p
// 1 -p
// 255 -s
// 0 -s
// 3 -e
// 15 -e
// 5 -f
// -3 -f
