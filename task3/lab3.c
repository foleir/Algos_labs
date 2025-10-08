#include <stdio.h> 
#include <stdlib.h> 
#include <math.h>
#include <string.h>

// -q
typedef struct {
    int solution_type;
    double x1;
    double x2;
} Solution;

// Функция для решения квадратного уравнения
Solution solve_quadratic(double epsilon, double a, double b, double c) {
    Solution result = {0, 0.0, 0.0};
    if (fabs(a) < epsilon) {
        if (fabs(b) < epsilon) {
            if (fabs(c) < epsilon) {
                result.solution_type = -1;
            } else {
                result.solution_type = 0;
            }
        } else {
            result.solution_type = 1;
            result.x1 = -c / b;
        }
        return result;
    }

    double discriminant = (b * b - 4 * a * c);
    if (fabs(discriminant) <= epsilon) {
        result.solution_type = 1;
        result.x1 = -b / (2 * a);
    } else if (discriminant < 0) {
        result.solution_type = 0;
    } else {
        result.solution_type = 2;
        double sqrt_discriminant = sqrt(discriminant);
        result.x1 = (-b - sqrt_discriminant) / (2 * a);
        result.x2 = (-b + sqrt_discriminant) / (2 * a);
    }
    return result;
}

// Функция для обработки и вывода результатов
void square(double epsilon, double a, double b, double c) {
    printf("%.06fx^2 + %.06fx + %.06f == 0\n", a, b, c);
    Solution solution = solve_quadratic(epsilon, a, b, c);
    int flag = solution.solution_type;
    if (flag == -1) {
        printf("Infinite number of solutions\n");
        return;
    } else if (flag == 0) {
        printf("No solutions\n");
        return;
    } else if (flag == 1) {
        printf("x = %.06f\n", solution.x1);
        return;
    } else {
        printf("x1 = %.06f\n", solution.x1);
        printf("x2 = %.06f\n", solution.x2);
        return;
    }
}

void permutate(double epsilon, double a, double b, double c) {
    double coeficients[3] = {a, b, c};
    int counter = 1;

    // Массив для хранения уже выведенных уникальных перестановок
    double printed[6][3];
    int printed_count = 0;

    for (int first = 0; first <= 2; ++first) {
        for (int second = 0; second <= 2; ++second) {
            for (int third = 0; third <= 2; ++third) {
                if ((third != second) && (second != first) && (third != first)) {
                    double x = coeficients[first];
                    double y = coeficients[second];
                    double z = coeficients[third];

                    // Проверка — не выводили ли уже такую комбинацию
                    int duplicate = 0;
                    for (int i = 0; i < printed_count; ++i) {
                        if (fabs(printed[i][0] - x) < epsilon &&
                            fabs(printed[i][1] - y) < epsilon &&
                            fabs(printed[i][2] - z) < epsilon) {
                            duplicate = 1;
                            break;
                        }
                    }

                    if (!duplicate) {
                        printf("%d - ", counter);
                        square(epsilon, x, y, z);
                        printf("-------------\n");
                        counter++;

                        // Сохраняем комбинацию 
                        printed[printed_count][0] = x;
                        printed[printed_count][1] = y;
                        printed[printed_count][2] = z;
                        printed_count++;
                    }
                }
            }
        }
    }
}


// -m
int  multipal(int a, int b) {
    if ((a == 0) || (b == 0)) {
        return -1;
    }
    if (a % b == 0) {
        return 0;
    }
    return 1;
}

// -t
int triangle_90(double epsilon, double a, double b, double c) {
    if ((a < epsilon) || (b < epsilon) || (c < epsilon)) { 
        
        return 2;
    }

    if (((a + b - c > epsilon) && (a + c - b > epsilon) && (b + c - a > epsilon)) == 0) {
        return 3;
    }

    if ((fabs(a*a + b*b - c*c) <= epsilon) || (fabs(a*a + c*c - b*b) <= epsilon) || (fabs(c*c + b*b - a*a) <= epsilon)) {
        return 0;
    }
    return 1;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Error. Required more args");
        return 1;
    }
    
    char *flag = argv[1];
    if (strlen(flag) != 2 || (flag[0] != '-' && flag[0] != '/')) {
        printf("Error. You need to make <num> <flag>\n");
        printf("Avaible flags: -h -p -s -e -a -f\n", argv[0]);
        return 1;
    }

    switch(flag[1]) {
        case 'q': {
            if (argc != 6) {
                printf("Error: '-q' requires Epsilon and 3 nums\n");
                return 1;
            }
            double epsilon = strtod(argv[2], NULL);
            double a = strtod(argv[3], NULL);
            double b = strtod(argv[4], NULL);
            double c = strtod(argv[5], NULL);
            
            permutate(epsilon, a, b, c);
            break;
        }
        case 'm': {
            if (argc != 4) {
                printf("Error: '-m' requires 2 nums\n");
                return 1;
            }
            double a = strtod(argv[2], NULL);
            double b = strtod(argv[3], NULL);
            if ((a-(int)a == 0) && (b-(int)b == 0)) {
                a = (int)a;
                b = (int)b;
                int res = multipal(a, b);
                if (res == -1) {
                    printf("Error, A or B are 0");
                } else if (res == 1) {
                    printf("False");
                } else {
                    printf("True");
                }
                return 1;
            } else {
                printf("nums must be INT");
                return 1;
            }
        } 
        case 't': {
            if (argc != 6) {
                printf("Error: '-t' requires Epsilon and 3 nums\n");
                return 1;
            }
            double epsilon = strtod(argv[2], NULL);
            double a = strtod(argv[3], NULL);
            double b = strtod(argv[4], NULL);
            double c = strtod(argv[5], NULL);
            
            int res = triangle_90(epsilon, a, b, c);
            if (res == 2) {
                printf("False. A side of a Triangle must be > epsilon");
            } else if (res == 3) {
                printf("False. Can't be a triangle");
            } else if (res == 1) {
                printf("False");
            } else {
                printf("True");
            }
            break;
        }
        default: {
            printf("Incorrect flag '-t' -'m' -'q'");
        }
    }
    return 1;
}
