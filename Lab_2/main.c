#include <stdio.h>

#include "models.h"
#include "generation.h"
#include "statistics.h"
#include "input.h"

int main(void) {

    tData data[DIRECTION_COUNT];
    tDirection_Statistics stats[DIRECTION_COUNT];

    int widths[DIRECTION_COUNT] = {
        51, 48, 47, 51, 56, 58, 49, 56, 56, 61
    };

    int repeat, mode;

    random_now();

    do {
        printf("Режимы:\n");
        printf("1 - случайная генерация\n");
        printf("2 - ручной ввод\n");
        read_number("Выберите режим", 1, 2, &mode);
        if (mode == 1) {
            generate_data(data);
        } else {
            generate_directions(data);
            input_data(data);
        }
        calculate_statistics(data, stats);

        printf("\nСПИСОК ВСЕХ ПОСТУПАЮЩИХ\n");

        for (int i = 0; i < DIRECTION_COUNT; i++) {
            printf("\n%s — %d человек\n", data[i].Direction, data[i].count);

            tPerson *person = data[i].Person;
            
            for (int j = 0; j < data[i].count; j++, person++) {
                printf("%d. %s %s %s\n",
                j + 1,
                person->Surname,
                person->Name,
                person->Patronymic);

                printf("   Русский: %d | Математика: %d"
                    " | Физика: %d | Информатика: %d"
                    " | Льгота: %s\n",
                    person->Points.Ru,
                    person->Points.Math,
                    person->Points.Phys,
                    person->Points.Inf,
                    person->Perk);
            }
        }

        if (mode == 2) {
            print_quota_warnings(data);
        }

        printf("\n+----------------------------------+-----------------------------------+--------------------------+-----------------------------------+\n");

        printf("| %-32s | %-45s | %-45s | %-45s |\n",
               "",
               "Средние баллы",
               "Количество поступивших",
               "Средние баллы");

        printf("+----------------------------------+-----------+--------+------+-------+--------+--------+--------+--------+--------+--------+--------+\n");

        printf("| %-43s | %17s | %9s | %7s | %9s"
               " | %9s | %10s | %9s"
               " | %9s | %9s | %9s | %9s |\n",
               "Направление",
               "Без льгот", "Все", "Мин.", "Макс.",
               "Отд.", "Особ.", "Цел.",
               "Рус.", "Мат.", "Физ.", "Инф.");

        printf("+----------------------------------+-----------+--------+------+-------+--------+--------+--------+--------+--------+--------+--------+\n");

        for (int i = 0; i < DIRECTION_COUNT; i++) {
            printf("| %-*s | %9.2f | %6.2f | %4d | %5d"
                   " | %6d | %6d | %6d"
                   " | %6.2f | %6.2f | %6.2f | %6.2f |\n",
                   widths[i],
                   data[i].Direction,
                   stats[i].Average_No_Benefit,
                   stats[i].Average_All,
                   stats[i].Min_Total,
                   stats[i].Max_Total,
                   stats[i].Perk_Count[2],
                   stats[i].Perk_Count[1],
                   stats[i].Perk_Count[3],
                   stats[i].Average_Ru,
                   stats[i].Average_Math,
                   stats[i].Average_Phys,
                   stats[i].Average_Inf);
        }

        printf("+----------------------------------+-----------+--------+------+-------+--------+--------+--------+--------+--------+--------+--------+\n");

        read_number("Повторить работу? 1 — да, 0 — нет",
                         0, 1, &repeat);

    } while (repeat == 1);

    return 0;
}
