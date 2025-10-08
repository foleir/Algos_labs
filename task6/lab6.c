#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// a) ln(1+x)/x
double f1(double x, double eps) {
    if (x < eps) {
        return 1.0; 
    }
    return log(1.0 + x) / x;
}

// b) exp(-x^2 / 2)
double f2(double x, double eps) {
    return exp(-x * x / 2.0);
}

// c) ln(1/(1-x)) = -ln(1-x)
double f3(double x, double eps) {
    if (x > 1.0 - eps) {
        return -log(eps);
    }
    return -log(1.0 - x);
}

// d) x^x = exp(x ln x)
double f4(double x, double eps) {
    if (x == 0.0) {
        return 1.0; 
    }   
    if (x < eps) {
        double xlnx = x * log(x);
        return 1.0 + xlnx + xlnx * xlnx / 2.0;
    }
    return exp(x * log(x));
}

// ∫ₐᵇ f(x)dx ≈ h/2 * [f(x₀) + 2f(x₁) + 2f(x₂) + ... + 2f(xₙ-₁) + f(xₙ)] - общая формула 
// h = (b - a)/n - шаг разбиения 
// x₀ = a, x₁ = a + h, ..., xₙ = b - узлы разбиения

// Метод трапеций
typedef double (*func_t)(double, double);

double trapezoidal_integral(func_t f, double a, double b, double eps, int* counter) {
    int n = 1;
    double step = (b - a) / n;
    double integral_prev = 0.0;
    double integral_cur = step/2 * (f(a, eps) + f(b, eps));
    *counter = 0;

    while (fabs(integral_cur - integral_prev) > eps && *counter < 1000000) {
        integral_prev = integral_cur;
        n *= 2;
        step = (b - a) / n;
        double sum = f(a, eps) + f(b, eps);
        for (int i = 1; i < n; i++) {
            sum += 2.0 * f(a + i*step, eps);
        }
        integral_cur = step/2 * sum;
        (*counter)++;
    }
    return integral_cur;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <epsilon>\n", argv[0]);
        return 1;
    }

    double eps = atof(argv[1]);
    if (eps <= 0.0) {
        printf("Error: epsilon must be positive\n");
        return 1;
    }

    double a = 0.0, b = 1.0;
    int counter;

    printf("a) ln(1+x)/x dx = %.10f (iterations: %d)\n",
           trapezoidal_integral(f1, a, b, eps, &counter), counter);

    printf("b) exp(-x^2/2) dx = %.10f (iterations: %d)\n",
           trapezoidal_integral(f2, a, b, eps, &counter), counter);

    printf("c) ln(1/(1-x)) dx = %.10f (iterations: %d)\n",
           trapezoidal_integral(f3, a, b, eps, &counter), counter);

    printf("d) x^x dx = %.10f (iterations: %d)\n",
           trapezoidal_integral(f4, a, b, eps, &counter), counter);

    return 0;
}
