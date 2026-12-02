/* Решение квадратных и линейных уравнений */
#include <stdio.h>
#include <math.h>

int main(void) {
    double a, b, c;
    double D, D_sqrt, x1, x2;
    double EPS = 1e-9;

    printf("Программа для решения квадратных уравнений вида: ax^2 + bx + c = 0\n");
    printf("Введите коэффициент a:\n");
    if (scanf("%lf", &a) != 1) {
        printf("Ошибка ввода.\n");

        return 1;
    }
    printf("Введите коэффициент b:\n");
    if (scanf("%lf", &b) != 1) {
        printf("Ошибка ввода.\n");

        return 1;
    }
    printf("Введите коэффициент c:\n");
    if (scanf("%lf", &c) != 1) {
        printf("Ошибка ввода.\n");

        return 1;
    }

    if (fabs(a) < EPS) {
        if (fabs(b) < EPS) {
            if (fabs(c) < EPS) {
                printf("Уравнение имеет бесконечно много решений.\n");
            } else {
                printf("Уравнение не имеет решений.\n");
            }
        } else {
            x1 = -c / b;
            if (fabs(x1) < EPS) x1 = 0.0;
            printf("Опа...нашёлся один корень: %.2f\n", x1);
        }
        
        return 0;
    }

    D = b * b - 4.0 * a * c;

    if (D <= -EPS) {    
        printf("Корней нет.\n");
    } else if (fabs(D) < EPS) {
        x1 = -b / (2.0 * a);
        if (fabs(x1) < EPS) x1 = 0.0;
        printf("Опа...нашёлся один корень: %.2f\n", x1);
    } else {
        D_sqrt = sqrt(D);
        x1 = (-b - D_sqrt) / (2.0 * a);
        x2 = (-b + D_sqrt) / (2.0 * a);
        if (fabs(x1) < EPS) x1 = 0.0;
        if (fabs(x2) < EPS) x2 = 0.0;
        printf("Ого...нашлось два корня: %.2f и %.2f\n", x1, x2);
    }

    return 0;
}