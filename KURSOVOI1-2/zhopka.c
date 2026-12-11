#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define MEASUREMENT_COUNT 50
#define X_MIN 700.0
#define X_MAX 1300.0
#define Q_MIN 43.0
#define Q_MAX 57.0

/* Читает значения из файла в массив. Возвращает 1 при успехе, 0 при ошибке */
int read_measurements(const char* file_name, double values[], int count)
{
    FILE* file = fopen(file_name, "r");
    if (file == NULL)
    {
        fprintf(stderr, "Не удалось открыть %s.\n", file_name);
        return 0;
    }

    for (int index = 0; index < count; ++index)
    {
        if (fscanf(file, "%lf", &values[index]) != 1 || !(values[index] >= X_MIN && values[index] <= X_MAX))
        {
            fprintf(stderr, "Ошибка чтения X[%d]. Требуется число от %.0f до %.0f.\n",
                index, X_MIN, X_MAX);
            fclose(file);
            return 0;
        }
    }

    char extra;
    if (fscanf(file, " %c", &extra) != EOF || ferror(file))
    {
        fprintf(stderr, "Файл %s должен содержать ровно %d чисел.\n",
            file_name, count);
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

/* Вычисляет значение параметра Q по заданному X */
double calculate_q(double x)
{
    if (x < 900.0)
    {
        double difference = x - 900.0;
        return difference * difference / 400.0 + 10.0;
    }
    if (x <= 1100.0)
    {
        return 3.0 * (x - 1000.0) + 50.0;
    }
    return 2.0 * sqrt(x - 1100.0 + 1.0) + 60.0;
}

/* Определяет состояние по значению Q (1 — Нормальное, 0 — Критическое) и выводит его */
int print_status(int index, double x, double q)
{
    int is_normal = (q >= Q_MIN && q <= Q_MAX);

    printf("X[%d] = %.2f кг/м^3, Q[%d] = %.2f\n", index, x, index, q);
    if (is_normal)
    {
        printf("Состояние: Нормальное\n\n");
    }
    else
    {
        printf("Состояние: Критическое\n\n");
    }

    return is_normal;
}
