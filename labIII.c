#include <stdio.h>
#include <math.h>

double machine_epsilon() {
    double eps = 1.0;
    while (1.0 + eps / 2.0 != 1.0)
        eps /= 2.0;
    return eps;
}

double taylor_2cos2x_minus2(double x, double eps, int *iter) {
    if (x == 0.0) {
        *iter = 0;
        return 0.0;
    }

    double term = -4.0 * x * x;
    double sum = term;
    int n = 1;

    while (fabs(term) >= eps && n < 100) {
        n++;
        term *= - (4.0 * x * x) / ((2 * n) * (2 * n - 1));
        sum += term;
    }

    *iter = n;
    return sum;
}

int main() {
    double eps = machine_epsilon() * 1e3;
    double a = 0.0, b = 0.5;
    int n = 10;

    printf("x\t\tTaylor\t\tLibrary\t\tIter\n");
    printf("---------------------------------------------------\n");

    for (int i = 0; i <= n; i++) {
        double x = a + (b - a) * i / n;
        int iter = 0;
        double taylor_val = taylor_2cos2x_minus2(x, eps, &iter);
        double lib_val = 2.0 * (cos(2.0 * x) - 1.0);
        printf("%.6f\t%.10f\t%.10f\t%d\n", x, taylor_val, lib_val, iter);
    }

    return 0;
}