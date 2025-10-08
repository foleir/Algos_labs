#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void process_d(FILE *in, FILE *out) {
    int ch;
    while ((ch = fgetc(in)) != EOF) {
        if (!isdigit(ch)) { // исключаем цифры
            fputc(ch, out);
        }
    }
}

void process_i(FILE *in, FILE *out) {
    char line[1024];
    while (fgets(line, sizeof(line), in)) {
        int count = 0;
        for (int i = 0; line[i]; i++) {
            if (isalpha(line[i])) {
                count++;
            }
        }
        fprintf(out, "%d\n", count);
    }
}

void process_s(FILE *in, FILE *out) {
    char line[1024];
    while (fgets(line, sizeof(line), in)) {
        int count = 0;
        for (int i = 0; line[i]; i++) {
            if (!isalpha(line[i]) && !isdigit(line[i]) && line[i] != ' ' && line[i] != '\n') {
                count++;
            }
        }
        fprintf(out, "%d\n", count);
    }
}

void process_a(FILE *in, FILE *out) {
    char line[1024];
    while (fgets(line, sizeof(line), in)) {
        for (int i = 0; line[i]; i++) {
            if (line[i] != '\n') { // не обрабатываем символ новой строки
                if (!isdigit(line[i])) {
                    fprintf(out, "%x", line[i]); // ASCII в hex
                } else {
                    fputc(line[i], out);
                }
            }
        }
        fputc('\n', out); // добавляем перевод строки для каждой строки
    }
}

int task(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s <flag> <input_file> [output_file]\n", argv[0]);
        return 1;
    }

    char *flag = argv[1];
    char *input_filename = argv[2];
    char output_filename[512];

    // Определяем имя выходного файла
    if (flag[1] == 'n') { // флаг с 'n' (например, -nd)
        if (argc < 4) {
            printf("Error. No input file.\n");
            return 1;
        }
        strcpy(output_filename, argv[3]);
    } else {
        snprintf(output_filename, sizeof(output_filename), "out_%s", input_filename);
    }

    FILE *input_file = fopen(input_filename, "r");
    if (!input_file) {
        printf("Error. Can't open this file.");
        return 1;
    }

    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        printf("Error. Can't open this file.");
        fclose(input_file);
        return 1;
    }

    // Обработка по флагу
    if (strchr(flag, 'd')) {
        process_d(input_file, output_file);
    } else if (strchr(flag, 'i')) {
        process_i(input_file, output_file);
    } else if (strchr(flag, 's')) {
        process_s(input_file, output_file);
    } else if (strchr(flag, 'a')) {
        process_a(input_file, output_file);
    } else {
        printf("Error. Unknown flag\n");
        fclose(input_file);
        fclose(output_file);
        return 1;
    }

    fclose(input_file);
    fclose(output_file);
    return 0;
}

// TESTS

#define BUFFER_SIZE 1024 
int run_test(const char *flag, const char *input_file, const char *expected_file) {
     // Создаём аргументы 
     char *argv[] = {"program", (char*)flag, (char*)input_file}; 
     int argc = 3; // Запускаем задачу 
     int ret = task(argc, argv); 
     if (ret != 0) { 
        printf("[FAIL] %s: Program exited with code %d\n", flag, ret); 
        return 0; } char output_file[BUFFER_SIZE]; 
        snprintf(output_file, BUFFER_SIZE, "out_%s", input_file); 
        FILE *out = fopen(output_file, "r"); FILE *exp = fopen(expected_file, "r"); 
        if (!out || !exp) { 
            printf("[FAIL] %s: Cannot open output or expected file\n", flag); 
            if (out) fclose(out); 
            if (exp) fclose(exp); 
            return 0; } 
            char out_line[BUFFER_SIZE], exp_line[BUFFER_SIZE]; 
            int pass = 1; 
            while (fgets(out_line, BUFFER_SIZE, out) && fgets(exp_line, BUFFER_SIZE, exp)) {
                if (strcmp(out_line, exp_line) != 0) { 
                    pass = 0; 
                    break; 
                } 
            } 
            if (fgets(out_line, BUFFER_SIZE, out) || fgets(exp_line, BUFFER_SIZE, exp)) { 
                pass = 0; // разная длина файлов 
                } 
                fclose(out); 
                fclose(exp); 
                if (pass) printf("[PASS] %s\n", flag); 
                else printf("[FAIL] %s: Output mismatch\n", flag); 
                return pass; 
            }

int main() {
    int total = 12; // добавлены краевые тесты
    int passed = 0;

    printf("Running automated tests...\n");

    // Обычные тесты
    printf("NORMAL TESTS\n");
    passed += run_test("-d", "input_d.txt", "expected_d.txt");
    passed += run_test("-i", "input_i.txt", "expected_i.txt");
    passed += run_test("-s", "input_s.txt", "expected_s.txt");
    passed += run_test("-a\n", "input_a.txt", "expected_a.txt");

    printf("EMPTY\n");
    // Краевые случаи — пустой файл
    passed += run_test("-d", "input_empty.txt", "expected_empty.txt");
    passed += run_test("-i", "input_empty.txt", "expected_empty.txt");
    passed += run_test("-s", "input_empty.txt", "expected_empty.txt");
    passed += run_test("-a\n", "input_empty.txt", "expected_empty.txt");


    printf("ANOTHER TASK CONDITION\n");
    // Краевые случаи — нет символов под условие
    passed += run_test("-d", "input_no_digits.txt", "expected_no_digits.txt");
    passed += run_test("-i", "input_no_letters.txt", "expected_no_letters.txt");
    passed += run_test("-s", "input_no_special.txt", "expected_no_special.txt");
    passed += run_test("-a", "input_only_digits.txt", "expected_only_digits.txt");

    printf("\n%d/%d tests passed.\n", passed, total);
    return 0;
}
