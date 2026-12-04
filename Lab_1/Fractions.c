/* Калькулятор дробей */
#include <stdio.h>
#include <limits.h>

#define LINE_SIZE 1024
#define ANSWER_SIZE 136


int read_line(char line[]) {
    int ch, i;

    i = 0;
    
    while ((ch = getchar()) != '\n') {
        if (LINE_SIZE - i - 1 > 0) {
            line[i++] = (char)ch;
        } else {
            while ((ch = getchar()) != '\n');

            return 0;
        }
    }

    line[i] = '\0';

    return 1;
}


int skip_spaces(char line[], int i) {
    while (line[i] == ' ') {
        i++;
    }

    return i;
}


int take_number(char line[], int i, char number[]) {
    int j;

    j = 0;

    i = skip_spaces(line, i);

    if (line[i] == '+' || line[i] == '-') {
        number[j++] = line[(i)++];
        i = skip_spaces(line, i);
    }

    if (line[i] < '0' || line[i] > '9') return 0;

    while (line[i] >= '0' && line[i] <= '9') {
        number[j++] = line[(i)++];
    }

    number[j] = '\0';

    return i;
}


int parse_input(char line[], int mode, char numbers[4][LINE_SIZE], char *operation) {
    int i, j, count;
    
    count = (mode == '1') ? 4 : 2;
    j = 0;
    
    for (i = 0; i < count; i++) {
        j = take_number(line, j, numbers[i]);
        if (j == 0) return 0;
        j = skip_spaces(line, j);
        if (i == 0 || i == 2) {
            if (line[j++] != '/') return 0;
        } else if (i == 1 && mode == '1') {
            if (line[j] == '\0') return 0;
            *operation = line[j++];
        }
    }

    return line[j] == '\0';
}


int read_numbers(char text[4][LINE_SIZE], int count, int numbers[4], int *fault) {
    int i, j, value, negative, digit;

    *fault = 0;

    for (i = 0; i < count; i++) {
        j = 0;
        negative = 0;
        value = 0;
        if (text[i][j] == '+' || text[i][j] == '-')
            negative = (text[i][j++] == '-');
        while (text[i][j] != '\0') {
            digit = text[i][j++] - '0';
            if (value > (INT_MAX - digit) / 10) {
                *fault = 4;
                return 0;
            }
            value = value * 10 + digit;
        }
        numbers[i] = negative ? -value : value;
    }
    return 1;
}


int Euclid(int a, int b) {
    a = (a < 0) ? -a : a;
    b = (b < 0) ? -b : b;
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}


int *mode_reduction(int num, int denom, int *fraction, int *fault) {
    int gcd;

    *fault = 0;

    if (denom == 0) {
        *fault = 1;

        return 0;
    }

    gcd = Euclid(num, denom);
    fraction[0] = num / gcd;
    fraction[1] = denom / gcd;

    if (fraction[1] < 0) {
        fraction[0] = -fraction[0];
        fraction[1] = -fraction[1];
    }

    return fraction;
}


int can_mult(int a, int b) {
    a = (a < 0) ? -a : a;
    b = (b < 0) ? -b : b;
    if (b != 0 && a > INT_MAX / b) return 0;

    return 1;
}


int can_add(int a, int b) {
    if (b > 0 && a > INT_MAX - b) return 0;
    if (b < 0 && a < -INT_MAX - b) return 0;

    return 1;
}


int *mode_oper(int num_1, int num_2, int denom_1, int denom_2, char operation, int *result, int *fault) {
    int num, denom, left, right, *fraction;

    *fault = 0;

    if (operation != '+' && operation != '-' && operation != '*' && operation != '/') {
        *fault = 2;

        return 0;
    }
    if (denom_1 == 0 || denom_2 == 0) {
        *fault = 1;

        return 0;
    }
    if (operation == '/' && num_2 == 0) {
        *fault = 3;

        return 0;
    }

    fraction = mode_reduction(num_1, denom_1, result, fault);
    num_1 = fraction[0];
    denom_1 = fraction[1];

    fraction = mode_reduction(num_2, denom_2, result, fault);
    num_2 = fraction[0];
    denom_2 = fraction[1];

    switch (operation) {
        case '+':
        case '-':
            if (!can_mult(num_1, denom_2) || !can_mult(num_2, denom_1) || !can_mult(denom_1, denom_2)) {
                *fault = 4;
                return 0;
            }
            left = num_1 * denom_2;
            right = num_2 * denom_1;
            denom = denom_1 * denom_2;
            if (operation == '-') right = -right;
            if (!can_add(left, right)) {
                *fault = 4;
                return 0;
            }
            num = left + right;
            break;

        case '*':
            if (!can_mult(num_1, num_2) || !can_mult(denom_1, denom_2)) {
                *fault = 4;
                return 0;
            }
            num = num_1 * num_2;
            denom = denom_1 * denom_2;
            break;

        case '/':
            if (!can_mult(num_1, denom_2) || !can_mult(denom_1, num_2)) {
                *fault = 4;
                return 0;
            }
            num = num_1 * denom_2;
            denom = denom_1 * num_2;
            break;
    }

    return mode_reduction(num, denom, result, fault);
}


char *mode_conversion(int num, int denom, char *answer, int *fault) {
    int copy, pos, i, *fraction, result[2];
    int whole, start, end;
    char temp;
    int remainder, digit, next;

    pos = 0;

    fraction = mode_reduction(num, denom, result, fault);
    if (fraction == 0) return 0;
    num = fraction[0];
    denom = fraction[1];

    copy = denom;
    while (copy % 2 == 0) copy /= 2;
    while (copy % 5 == 0) copy /= 5;
    if (copy != 1) {
        *fault = 5;

        return 0;
    }

    if (num < 0) {
        answer[pos++] = '-';
        num = -num;
    }

    whole = num / denom;
    start = pos;
    do {
        answer[pos++] = (char)('0' + whole % 10);
        whole /= 10;

    } while (whole != 0);
    end = pos - 1;

    while (start < end) {
        temp = answer[start];
        answer[start] = answer[end];
        answer[end] = temp;
        start++;
        end--;
    }

    remainder = num % denom;

    if (remainder != 0) answer[pos++] = ',';

    while (remainder != 0) {
        digit = 0;
        next = 0;
        for (i = 0; i < 10; i++) {
            if (next >= denom - remainder) {
                next -= denom - remainder;
                digit++;
            } else {
                next += remainder;
            }
        }
        answer[pos++] = (char)('0' + digit);
        remainder = next;
    }

    answer[pos] = '\0';

    return answer;
}


int main(void) {
    char line[LINE_SIZE];
    char text[4][LINE_SIZE];

    int state, i, fault;
    char mode, operation;

    int count, numbers[4], *fraction;
    int result[2];

    char *answer;
    char decimal[ANSWER_SIZE];

    while (1) {
        i = 0;
        fault = 0;
        operation = '+';

        printf("\nВыберите режим работы программы:\n");
        printf("1 — операции с дробями\n");
        printf("2 — сокращение дроби\n");
        printf("3 — перевод в десятичную дробь\n");
        printf("0 — выход\n");

        state = read_line(line);
        if (state == 0) {
            printf("Ошибка: слишком длинная строка.\n");

            continue;
        }

        i = skip_spaces(line, i);
        if (line[i] < '0' || line[i] > '3') {
            printf("Ошибка: введите одну цифру от 0 до 3.\n");

            continue;
        }
        mode = line[i++];
        i = skip_spaces(line, i);
        if (line[i] != '\0') {
            printf("Ошибка: введите одну цифру от 0 до 3.\n");

            continue;
        }

        if (mode == '0') {
            printf("Программа завершена.\n");
            break;
        }

        if (mode == '1') {
            printf("Введите выражение, например: 1/2 + 3/4\n");
            printf("Операции: + - * /\n");
        } else {
            printf("Введите дробь, например: 1/2\n");
        }

        state = read_line(line);
        if (state == 0) {
            printf("Ошибка: слишком длинная строка (максимум %d символов).\n", LINE_SIZE - 1);

            continue;
        }
        if (!parse_input(line, mode, text, &operation)) {
            printf("Ошибка: неверный формат. Используйте целые числа.\n");

            continue;
        }

        count = (mode == '1') ? 4 : 2;
        
        if (read_numbers(text, count, numbers, &fault)) {
            switch (mode) {
                case '1':
                    fraction = mode_oper(numbers[0], numbers[2], numbers[1], numbers[3], operation, result, &fault);
                    if (fraction != 0) {
                        printf("==================================\n");
                        if (fraction[1] == 1) {
                            printf("Ответ: %d\n", fraction[0]);
                        } else {
                            printf("Ответ: %d/%d\n", fraction[0], fraction[1]);
                        }
                        printf("==================================\n");
                    }
                    break;
                case '2':
                    fraction = mode_reduction(numbers[0], numbers[1], result, &fault);
                    if (fraction != 0) {
                        if (Euclid(numbers[0], numbers[1]) == 1) {
                            printf("Дробь несократима.\n");
                        }
                        printf("==================================\n");
                        if (fraction[1] == 1) {
                            printf("Ответ: %d\n", fraction[0]);
                        } else {
                            printf("Ответ: %d/%d\n", fraction[0], fraction[1]);
                        }
                        printf("==================================\n");
                    }
                    break;
                case '3':
                    answer = mode_conversion(numbers[0], numbers[1], decimal, &fault);
                    if (answer != 0) {
                        printf("==================================\n");
                        printf("Ответ: %s\n", answer);
                        printf("==================================\n");
                    }
                    break;
            }
        }

        switch (fault) {
            case 1:
                printf("Ошибка: знаменатель не может быть нулём.\n");
                break;
            case 2:
                printf("Ошибка: неизвестная операция.\n");
                break;
            case 3:
                printf("Ошибка: нельзя делить на нулевую дробь.\n");
                break;
            case 4:
                printf("Ошибка: число или промежуточный результат выходит за диапазон от %d до %d.\n",
                        INT_MIN + 1, INT_MAX);
                break;
            case 5:
                printf("Дробь нельзя представить в виде конечной десятичной дроби.\n");
                break;
        }
    }

    return 0;
}