#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>


int digiting(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'Z') {
        return 10 + c - 'A';
    }
    return -1;
}

long long system_to_decimal(char* number, int system) {
    int length = strlen(number);
    long long result = 0;
    long long power = 1;

    int digit; 
    long long add_value;
    // Обрабатываем цифры справа налево
    for (int i = length - 1; i >= 0; --i) {
        digit = digiting(number[i]);
        
        if (digit == -1) {
            printf("Error. Invalid for system %d\n", system);
            return 0;
        }
        
        // Проверка на переполнение
        if (digit > 0 && power > LLONG_MAX / digit) {
            printf("Error: number too large\n");
            return 0;
        }
        
        add_value = digit * power;
        if (result > (LLONG_MAX - add_value)) {
            printf("Error: number too large\n");
            return 0;
        }

        if ((i > 0) && (power > LLONG_MAX / system)) {
            printf("Error: number too large\n");
            return 0;
        }
        result += add_value;
        power *= system;
    }
    return result;
}

int find_min_base(char* str) {
    int max_digit = 0;
    int len = strlen(str);
    for (int i = 0; i < len; ++i) {
        int digit_value = digiting(str[i]);
        if (digit_value == -1) {
            return -1;
        }
        if (digit_value > max_digit) {
            max_digit = digit_value;
        }
    }
    return (max_digit <= 1) ? 2 : max_digit + 1;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: <input_file> <output_file>\n");
        return 1;
    }
    
    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file\n");
        return 1;
    }
    
    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file\n");
        fclose(input_file);
        return 1;
    }
    
    char buffer[1024];
    char number[1024];

    while (fgets(buffer, sizeof(buffer), input_file) != NULL) {
        char* curr = buffer;
        while (*curr != '\0') {
            // Пропуск пробелов
            while (isspace((unsigned char)*curr)) {
                curr++;
            }
            
            if (*curr == '\0') {
                break;
            }
            
            // Извлекание числа
            int pos = 0;
            while (*curr != '\0' && !isspace((unsigned char)*curr)) {
                if (pos < sizeof(number) - 1) {
                    number[pos] = *curr;
                    pos++;
                }
                curr++;
            }
            number[pos] = '\0';
            if (strlen(number) == 0) { 
                continue;
            }
            
            // Убирание ведущих 0
            char* cleaned_number = number;
            int sign = 1;
            if (cleaned_number[0] == '-' && cleaned_number[1] != '\0') {
                sign = 0;
                cleaned_number++;
            }
            while (cleaned_number[0] == '0'  && cleaned_number[1] != '\0') {
                cleaned_number++;
            }
            
            // Поиск СС
            int min_base = find_min_base(cleaned_number);
            if (min_base == -1) {
                fprintf(stderr, "Warning: skipped invalid number: %s\n", number);
                continue;
            }

            

            // Перевод в 10-чную
            long long decimal_value = system_to_decimal(cleaned_number, min_base);
            if (sign || decimal_value == 0) {
                fprintf(output_file, "%s %d %lld\n", cleaned_number, min_base, decimal_value);
            } else {
                fprintf(output_file, "-%s %d -%lld\n", cleaned_number, min_base, decimal_value);
            }
            
        }
    }
    fclose(input_file);
    fclose(output_file);
    return 0;
}
