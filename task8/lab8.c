#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

int char_to_val(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'Z') {
        return 10 + (c - 'A');
    }
    if (c == '-') {
        return -2;
    }
    return -1;
}

long long convert_to_dec(const char* str, int base) {
    if (base < 2 || base > 36) {
        printf("Error: base out of range\n");
        return -1;
    }

    int len = strlen(str);
    long long res = 0, mult = 1;
    int sign = 1;

    for (int pos = len - 1; pos >= 0; --pos) {
        int val = char_to_val(str[pos]);
        if (val == -2) {
            sign = -1;
            continue;
        }
        if (val < 0 || val >= base) {
            printf("Error: invalid digit for base %d\n", base);
            return 0;
        }

        if (val > 0 && mult > LLONG_MAX / val) {
            printf("Error: overflow\n");
            return 0;
        }
        long long add = (long long)val * mult;
        if (res > LLONG_MAX - add) {
            printf("Error: overflow\n");
            return 0;
        }

        if (pos > 0 && mult > LLONG_MAX / base) {
            printf("Error: overflow\n");
            return 0;
        }

        res += add;
        mult *= base;
    }
    return sign * res;
}

void convert_from_dec(long long num, int base, char* out, int max_len) {
    if (max_len < 2) {
        return;
    }

    if (num == 0) {
        snprintf(out, max_len, "0");
        return;
    }

    const char symbols[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char tmp[70];
    int idx = 0, neg = 0;

    if (num < 0) {
        neg = 1;
        num = -num;
    }

    while (num > 0 && idx < 64) {
        tmp[idx++] = symbols[num % base];
        num /= base;
    }

    int k = 0;
    if (neg) out[k++] = '-';
    for (int j = idx - 1; j >= 0; --j) out[k++] = tmp[j];
    out[k] = '\0';
}

int main(void) {
    int base;
    char buf[256];
    long long max_abs_val = 0;

    printf("Enter base:\n");
    if (scanf("%d", &base) != 1) {
        printf("Error: cannot read base\n");
        return 1;
    }
    if (base < 2 || base > 36) {
        printf("Error: base out of range\n");
        return 1;
    }

    printf("Enter numbers (Stop to finish):\n");
    while (scanf("%s", buf) == 1 && strcmp(buf, "Stop") != 0) {
        long long val = convert_to_dec(buf, base);
        if (val == 0) {
            continue;
        }
        if (llabs(val) > llabs(max_abs_val)) {
            max_abs_val = val;
        }
    }

    int bases[5] = {base, 9, 18, 27, 36};
    printf("Results:\n");
    for (int i = 0; i < 5; i++) {
        char res_str[70];
        convert_from_dec(max_abs_val, bases[i], res_str, sizeof(res_str));
        printf("%2d -> %s\n", bases[i], res_str);
    }

    return 0;
}
