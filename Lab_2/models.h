#ifndef MODELS_H
#define MODELS_H

#define SURNAME_SIZE 33
#define NAME_SIZE 25
#define PATRONYMIC_SIZE 41
#define PERK_SIZE 19
#define DIRECTION_NAME_SIZE 61
#define DIRECTION_COUNT 10
#define MIN_PERSONS 11
#define MAX_PERSONS 99

typedef struct {
    int Ru;
    int Math;
    int Phys;
    int Inf;
} tPoints;

typedef struct {
    char Surname[SURNAME_SIZE];
    char Name[NAME_SIZE];
    char Patronymic[PATRONYMIC_SIZE];
    tPoints Points;
    char Perk[PERK_SIZE];
} tPerson;

typedef struct {
    char Direction[DIRECTION_NAME_SIZE];
    tPerson Person[MAX_PERSONS];
    int count;
} tData;

#endif