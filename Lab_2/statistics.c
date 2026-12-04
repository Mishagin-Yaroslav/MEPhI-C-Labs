#include <string.h>

#include "statistics.h"

int get_total(tPerson *person) {
    int third;

    if (person->Points.Phys > person->Points.Inf) {
        third = person->Points.Phys;
    } else {
        third = person->Points.Inf;
    }

    return person->Points.Ru
         + person->Points.Math
         + third;
}

void calculate_statistics(tData data[DIRECTION_COUNT],
    tDirection_Statistics stats[DIRECTION_COUNT]) {

    int sum_no_benefit = 0;
    int sum_all = 0;
    int count_no_benefit = 0;

    int sum_ru = 0;
    int sum_math = 0;
    int sum_phys = 0;
    int sum_inf = 0;

    int total = -1, perk_index = -1;
    int count;

    char perks[5][PERK_SIZE] = {
        "НЕТ",
        "ОСОБАЯ",
        "ОТДЕЛЬНАЯ",
        "ЦЕЛЕВАЯ",
        "БВИ"
    };

    for (int i = 0; i < DIRECTION_COUNT; i++) {
        sum_no_benefit = 0;
        sum_all = 0;
        count_no_benefit = 0;

        sum_ru = 0;
        sum_math = 0;
        sum_phys = 0;
        sum_inf = 0;

        stats[i].Min_Total = 301;
        stats[i].Max_Total = 0;

        for (int k = 0; k < BENEFIT_COUNT; k++) {
            stats[i].Perk_Count[k] = 0;
        }

        tPerson *person = data[i].Person;

        for (int j = 0; j < data[i].count; j++, person++) {
            total = get_total(person);

            if (total < stats[i].Min_Total) {
                stats[i].Min_Total = total;
            }

            if (total > stats[i].Max_Total) {
                stats[i].Max_Total = total;
            }

            sum_ru += person->Points.Ru;
            sum_math += person->Points.Math;
            sum_phys += person->Points.Phys;
            sum_inf += person->Points.Inf;

            perk_index = -1;

            for (int k = 0; k < BENEFIT_COUNT; k++) {
                if (strcmp(person->Perk, perks[k]) == 0) {
                    perk_index = k;
                    break;
                }
            }

            if (perk_index != -1) {
                stats[i].Perk_Count[perk_index]++;
            }

            if (perk_index == 0) {
                sum_no_benefit += total;
                count_no_benefit++;
            }

            if (perk_index == 4) {
                sum_all += 300;
            } else {
                sum_all += total;
            }
        }

        count = data[i].count;

        if (count_no_benefit > 0) {
            stats[i].Average_No_Benefit =
                (float)sum_no_benefit / (count_no_benefit * 3);
        } else {
            stats[i].Average_No_Benefit = 0;
        }

        if (count > 0) {
            stats[i].Average_All = (float)sum_all / (count * 3);

            stats[i].Average_Ru = (double)sum_ru / count;
            stats[i].Average_Math = (double)sum_math / count;
            stats[i].Average_Phys = (double)sum_phys / count;
            stats[i].Average_Inf = (double)sum_inf / count;
        } else {
            stats[i].Average_All = 0;
            stats[i].Average_Ru = 0;
            stats[i].Average_Math = 0;
            stats[i].Average_Phys = 0;
            stats[i].Average_Inf = 0;
            stats[i].Min_Total = 0;
            stats[i].Max_Total = 0;
        }
    }
}
