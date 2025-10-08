#define _USE_MATH_DEFINES

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ITER 10000

// e
// Предел: e = lim (1 + 1/n)^n
double e_limit(double epsilon) {
    double prev = 0.0; 
    double val = 0.0;
    for (int n = 1; n < MAX_ITER; ++n) {
        val = pow(1.0 + 1.0 / n, n);
        if (n > 1 && fabs(prev - val) < epsilon) {
            break;
        }
        prev = val;
    }
    return val;
}

//Ряд: e = sum(1/n!) через ряд Тейлора
double e_series(double epsilon) {
    double sum = 1.0;
    double val = 1.0; // текущий член ряда
    for (int n = 1; val > epsilon; ++n) {
        val /= n;
        sum += val;
    }
    return sum;
}

// Уравнение: ln(x) = 1
double e_equation(double epsilon) {
    double x = 2.0; // начальное приближение к корню
    // метод Ньютона (формула: x_{n+1} = x_n - f(x)/f'(x))
    for (int i = 0; i < MAX_ITER; ++i) {
        double func = log(x) - 1;
        double funcprime = 1/x;
        double next = x - func/funcprime;
        if (fabs(next - x) < epsilon) {
            break;
        }
        x = next;
    }
    return x;
}

// π

// Предел π 
// Использую логарифмы, чтобы избежать переполнения: log(pi) = 4(n * ln2 + ln(n!)) - ln(n) - 2ln((2n)!), затем потенцировать
double ln_factorial(int n) {
    double sum = 0.0;
    for (int k = 1; k <= n; ++k) {
        sum += log(k);
    }
    return sum;
}

double pi_limit(double epsilon) {
    double prev = 0.0;
    double pi = 0.0;
    for (int n = 1; n <= MAX_ITER; ++n) {
        double ln_num = 4 * (n * log(2) + ln_factorial(n));
        double ln_den = log(n) + 2 * ln_factorial(2 * n);
        pi = exp(ln_num - ln_den);
        if(fabs(prev - pi) < epsilon) {
            break;
        }
        prev = pi;
    }
    return pi;
}


// Ряд: π = 4 * sum((-1)^(n-1)/(2n-1)) через ряд Лейбница
double pi_series(double epsilon) {
    double sum = 0.0;
    int n = 1;
    double val = 1.0; // первый член ряда
    while (fabs(val) > epsilon) {
        val = ((n % 2 == 1) ? 1.0 : -1.0) / (2.0 * n - 1.0); // чередуем знак
        sum += val;
        n++;
    }
    return 4 * sum;
}

// Уравнение cos(x) = -1 → x = π
double pi_equation(double epsilon) {
    double x = 3.0;
    for (int i = 0; i < MAX_ITER; ++i) {
        double func = cos(x) + 1;
        double funcprime = -sin(x);
        double next = x - func/funcprime;
        if (fabs(next - x) < epsilon) {
            break;
        }
        x = next;
    }
    return x;
}

// ln 2
// Предел ln(2) = lim n * ( (2^1/n) - 1 )
double ln2_limit(double epsilon) {
    double ln2 = 0;
    for (int n = 1; n < MAX_ITER; ++n) {
        double next = n * (pow(2, 1.0 / n) - 1);
        if (fabs(next - ln2) < epsilon) {
            break;
        }
        ln2 = next;
    }
    return ln2;
}

// Ряд: ln 2 = sum((-1)^(n-1)/n)
double ln2_series(double epsilon) {
    double sum = 0.0;
    int n = 1;
    double val = 1.0;  // первый член ряда
    while (fabs(val) > epsilon) {
        val = ((n % 2 == 1) ? 1.0 : -1.0) / n;  // знак +1, -1 чередуется
        sum += val;
        n++;
    }
    return sum;
}

// Уравнение: e^x = 2
double ln2_equation(double epsilon) {
    double x = 1.0;
    for (int i = 0; i < MAX_ITER; i++) {
        double f = exp(x) - 2;
        double fprime = exp(x);
        double next = x - f/fprime;
        if (fabs(next - x) < epsilon) { 
            break;
        }
        x = next;
    }
    return x;
}

// sqrt(2)
// Предел 
double sqrt2_limit(double epsilon) {
    double x = -0.5;
    for (int i = 0; i < MAX_ITER; i++) {
        double next = x - pow(x, 2) / 2 + 1;
        if (fabs(next - x) < epsilon) {
            break;
        }
        x = next;
    }
    return x;
}

// sqrt(2) = ∏ (2^(1/2^k))
double sqrt2_product(double epsilon) {
    double prod = 1.0;
    double prev;
    for (int k = 1; k < MAX_ITER; k++) { 
        prev = prod;
        prod *= pow(2, 1.0 / pow(2, k)); // произведение членов 2^(1/2^k)
        if (fabs(prod - prev) < epsilon) {
            break;
        }
    }
    return sqrt(prod); // берём корень из произведения, чтобы получить √2
}

// Уравнение: x^2 = 2
double sqrt2_equation(double epsilon) {
    double x = 1.0;
    for (int i = 0; i < MAX_ITER; i++) {
        double f = x * x - 2;
        double fprime = 2 * x;
        double next = x - f/fprime;
        if (fabs(next - x) < epsilon) {
            break;
        }
        x = next;
    }
    return x;
}

// γ (Эйлер-Маскерони)
// предел
// ln(C(m,k)) = ln(m!) - ln(k!) - ln((m-k)!)

double gamma_limit(double epsilon) {
    double gamma = 0.0L;
    double prev_gamma = 0.0L;

    for (int m = 1; m <= MAX_ITER; ++m) {
        double sum = 0.0L;
        for (int k = 1; k <= m; ++k) {
            double k_d = (double)k;
            sum += 1.0 / k_d;
        }
        double m_d = (double)m;
        gamma = sum - logl(m_d);
        if (m > 10.0 && fabsl(gamma - prev_gamma) < epsilon) {
            return gamma; // выходим, когда достигаем точности
        }
        prev_gamma = gamma; 
    }
    return gamma;
}


double gamma_series(double epsilon) { 
    double sum = - M_PI * M_PI / 6.0;
    double prev = sum;
    for (int k = 2; k < MAX_ITER; ++k) {
        double val = 1.0 / pow(floor(sqrt(k)), 2) - 1.0 / k;
        if (fabs(prev - val) < epsilon) { 
            sum += val;
            break; 
        }
        sum += val;
        prev = val;
    } 
    return sum; 
}

bool is_prime(int n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (int i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

// Уравнение
double gamma_equation(double eps) {
    double prev = 0.0;
    double result = 0.0;

    for (int t = 10; t < MAX_ITER; t *= 2) {
        double prod = 1.0;
        for (int p = 2; p <= t; p++) {
            if (is_prime(p)) {
                prod *= ((double)(p - 1)) / (double)p;
            }
        }
        double val = log((double)t) * prod;
        result = -log(val);   // e^{-γ} = lim(...) → γ = -ln(lim(...))
        if (fabs(result - prev) < eps) break;
        prev = result;
    }
    return result;
}

int main() {
    double epsilon;
    printf("Accuracy value epsilon: ");
    scanf("%lf", &epsilon);
    printf("=== Calculations of maths constants ===\n\n");
    printf("e:     limit=%.10f, series=%.10f, equation=%.10f, real=%.10f\n",
           e_limit(epsilon), e_series(epsilon), e_equation(epsilon), exp(1));
    printf("pi:    limit=%.10f, series=%.10f, equation=%.10f, real=%.10f\n",
           pi_limit(epsilon), pi_series(epsilon), pi_equation(epsilon), M_PI);
    printf("ln2:   limit=%.10f, series=%.10f, equation=%.10f, real=%.10f\n",
           ln2_limit(epsilon), ln2_series(epsilon), ln2_equation(epsilon), log(2));
    printf("sqrt2: limit=%.10f, product=%.10f, equation=%.10f, real=%.10f\n",
           sqrt2_limit(epsilon), sqrt2_product(epsilon), sqrt2_equation(epsilon), sqrt(2));
    printf("gamma: limit=%.10f, series=%.10f, equation=%.10f, real: 0.57721566\n",
        gamma_limit(epsilon), gamma_series(epsilon), gamma_equation(epsilon));
    return 0;
    }