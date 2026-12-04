#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "generation.h"

int random(int min, int max) {
    return min + rand() % (max - min + 1);
}

void random_now(void) {
    srand((unsigned int)time(NULL));
}

tPerson generate_person() {
    tPerson person;
    char surnames[15][SURNAME_SIZE] = {
        "Мишагин", "Ерохин", "Бондарев", "Кузнецов", "Бельчинков", "Яновский", "Антипов", "Каспари",
        "Цыганков", "Филатов", "Нигоян", "Мамадраимов", "Керский", "Врублевский", "Каменский"
    };

    char names[15][NAME_SIZE] = {
        "Ярослав", "Андрей", "Владислав", "Александр", "Федор", "Дмитрий", "Глеб",
        "Тихон", "Лев", "Дарий", "Михаил", "Артём", "Матвей", "Нестор", "Богдан"
    };

    char patronymics[15][PATRONYMIC_SIZE] = {
        "Владимирович", "Викторович", "Дмитриевич", "Вячеслалович", "Максимович",
        "Сергеевич", "Андреевич", "Василович", "Павлович", "Русланович",
        "Николаевич", "Шукратович", "Хазизович", "Бранислалович", "Романович"
    };

    char perks[5][PERK_SIZE] = {
        "НЕТ",
        "ОСОБАЯ",
        "ОТДЕЛЬНАЯ",
        "ЦЕЛЕВАЯ",
        "БВИ"
    };

    strcpy(person.Surname, surnames[random(0, 14)]);
    strcpy(person.Name, names[random(0, 14)]);
    strcpy(person.Patronymic, patronymics[random(0, 14)]);

    person.Points.Ru = random(70, 100);
    person.Points.Math = random(75, 100);
    person.Points.Phys = random(75, 100);
    person.Points.Inf = random(75, 100);

    strcpy(person.Perk, perks[random(0, 4)]);

    return person;
}

void generate_directions(tData data[DIRECTION_COUNT]) {
    char direction_names[DIRECTION_COUNT][DIRECTION_NAME_SIZE] = {
        "Квантовый инжиниринг",
        "Материаловедение",
        "История искуссва",
        "Теоретическая физика",
        // "Физика экстремального состояния вещества",
        // "Химическая технология",
        "Фотоника и оптоинформатика",
        // "Ядерные реакторы и материалы",
        "Физика конденсированных сред",
        "Лазерная инженерия",
        // "Инжиниринг и эксплуатация атомных станций",
        "Виноделия и шашлыковедения",
        "Физика элементарных частиц",
        "Управляемый термоядерный синтез",
        // "Техническая физика"
    };
    
    for (int i = 0; i < DIRECTION_COUNT; i++) {
        strcpy(data[i].Direction, direction_names[i]);
        data[i].count = 0;
    }
}

void generate_data(tData data[DIRECTION_COUNT]) {

    generate_directions(data);



    for (int i = 0; i < DIRECTION_COUNT; i++) {
        data[i].count = random(MIN_PERSONS, MAX_PERSONS);
        int quota_min = (data[i].count + 9) / 10;
        
        tPerson *person = data[i].Person;
        for (int j = 0; j < data[i].count; j++, person++) {
            *person = generate_person();

            if (j < quota_min) {
                strcpy(person->Perk, "ОСОБАЯ");
            } else if (j < 2 * quota_min) {
                strcpy(person->Perk, "ОТДЕЛЬНАЯ");
            }
        }
    }
}
