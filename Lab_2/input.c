#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "input.h"

void read_number(char prompt[], int min, int max, int *value) {

    char text[256];
    char rest[256];
    int number;
    char *end;

    while (1) {
        printf("%s (%d–%d):\n", prompt, min, max);

        fgets(text, sizeof(text), stdin);

        end = strchr(text, '\n');
        if (end != NULL) {
            *end = '\0';
        } else if (strlen(text) == sizeof(text) - 1) {

            while (fgets(rest, sizeof(rest), stdin) != NULL) {
                if (strchr(rest, '\n') != NULL) {
                    break;
                }
            }

            printf("Ошибка: слишком длинное число.\n");
            continue;
        }
        if (text[0] == '\0') {
            printf("Ошибка: введите число.\n");
            continue;
        }
        if (strlen(text) > 9) {
            printf("Ошибка: слишком длинное число.\n");
            continue;
        }

        number = atoi(text);
        if (number >= min && number <= max) {
            *value = number;

            return;
        }

        printf("Ошибка: введите целое число от %d до %d.\n", min, max);
    }
}

int read_person(tPerson *person) {

    char fields[8][256];
    char perks[5][PERK_SIZE] = {
        "НЕТ", "ОСОБАЯ", "ОТДЕЛЬНАЯ", "ЦЕЛЕВАЯ", "БВИ"
    };
    size_t name_sizes[3] = {SURNAME_SIZE, NAME_SIZE, PATRONYMIC_SIZE};
    int perk_index = -1;
    int points[4];

    char rest[256];
    
    scanf("%255s %255s %255s %255s %255s %255s %255s %255s",
        fields[0], fields[1], fields[2], fields[3],
        fields[4], fields[5], fields[6], fields[7]);

    while (fgets(rest, sizeof(rest), stdin) != NULL) {
        if (strchr(rest, '\n') != NULL) {
            break;
        }
    }

    for (int i = 0; i < 3; i++) {
        if (strlen(fields[i]) >= name_sizes[i]) {

            return 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (strlen(fields[i + 3]) > 3) {

            return 0;
        }
        points[i] = atoi(fields[i + 3]);
        if (points[i] < 0 || points[i] > 100) {

            return 0;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (strcmp(fields[7], perks[i]) == 0) {
            perk_index = i;
            break;
        }
    }
    if (perk_index == -1) {

        return 0;
    }
    strcpy(person->Surname, fields[0]);
    strcpy(person->Name, fields[1]);
    strcpy(person->Patronymic, fields[2]);
    person->Points.Ru = points[0];
    person->Points.Math = points[1];
    person->Points.Phys = points[2];
    person->Points.Inf = points[3];
    strcpy(person->Perk, perks[perk_index]);
    return 1;
}

void input_data(tData data[DIRECTION_COUNT]) {

    int state;
    int person_valid[MAX_PERSONS];

    printf("\nФормат строки: Фамилия Имя Отчество Рус Мат Физ Инф Льгота\n");
    printf("Пример: Мишагин Ярослав Владимирович 80 90 70 85 НЕТ\n");
    printf("Баллы: 0–100. Льгота: НЕТ, ОСОБАЯ, "
           "ОТДЕЛЬНАЯ, ЦЕЛЕВАЯ, БВИ (заглавными буквами).\n");

    for (int i = 0; i < DIRECTION_COUNT; i++) {

        printf("\n%s\n", data[i].Direction);

        read_number("Количество поступающих",
                         MIN_PERSONS, MAX_PERSONS, &data[i].count);

        printf("Вставьте список из %d строк, без нумерации и пустых строк:\n",
               data[i].count);

        tPerson *person = data[i].Person;
        
        for (int j = 0; j < data[i].count; j++, person++) {
            state = read_person(person);
            person_valid[j] = state;
        }

        person = data[i].Person;

        for (int j = 0; j < data[i].count; j++, person++) {
            while (!person_valid[j]) {
                printf("Ошибка в данных поступающего %d. Введите их заново "
                       "(ФИО, четыре балла 0–100, льгота: НЕТ/ОСОБАЯ/ОТДЕЛЬНАЯ/ЦЕЛЕВАЯ/БВИ):\n", j + 1);

                state = read_person(person);
                person_valid[j] = state;
            }
        }
    }
}

void print_quota_warnings(tData data[DIRECTION_COUNT]) {
    for (int i = 0; i < DIRECTION_COUNT; i++) {
        int quota_min = (data[i].count + 9) / 10;
        int special_count = 0;
        int separate_count = 0;

        tPerson *person = data[i].Person;
        for (int j = 0; j < data[i].count; j++, person++) {
            if (strcmp(person->Perk, "ОСОБАЯ") == 0) {
                special_count++;
            } else if (strcmp(person->Perk, "ОТДЕЛЬНАЯ") == 0) {
                separate_count++;
            }
        }

        if (special_count < quota_min) {
            printf("Предупреждение (%s): особая квота — %d из %d, "
                   "нужно не менее %d (10%%). Работа продолжается.\n",
                   data[i].Direction, special_count, data[i].count, quota_min);
        }
        if (separate_count < quota_min) {
            printf("Предупреждение (%s): отдельная квота — %d из %d, "
                   "нужно не менее %d (10%%). Работа продолжается.\n",
                   data[i].Direction, separate_count, data[i].count, quota_min);
        }
    }
}
