#define BENEFIT_COUNT 5

#include "models.h"

typedef struct {
    float Average_No_Benefit;
    float Average_All;

    int Min_Total;
    int Max_Total;

    int Perk_Count[BENEFIT_COUNT];

    double Average_Ru;
    double Average_Math;
    double Average_Phys;
    double Average_Inf;
} tDirection_Statistics;

void calculate_statistics(tData data[DIRECTION_COUNT],
    tDirection_Statistics stats[DIRECTION_COUNT]);