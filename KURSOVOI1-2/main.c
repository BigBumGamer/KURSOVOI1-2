#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include "head.h"
#define MEASUREMENT_COUNT 50
#define X_MIN 700.0
#define X_MAX 1300.0
#define Q_MIN 43.0
#define Q_MAX 57.0

int main(void)
{
    const char* file_name = "data.txt";
    double values[MEASUREMENT_COUNT];

    setlocale(LC_ALL, "Russian");
    printf("Мониторинг реактора: плотность смеси (вариант 13)\n");
    printf("Допустимый диапазон Q: [%.2f; %.2f]\n\n", Q_MIN, Q_MAX);

    if (!read_measurements(file_name, values, MEASUREMENT_COUNT))
    {
        return 1;
    }

    for (int index = 0; index < MEASUREMENT_COUNT; ++index)
    {
        double q = calculate_q(values[index]);
        print_status(index, values[index], q);
    }

    return 0;
}
