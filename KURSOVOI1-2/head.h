#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define MEASUREMENT_COUNT 50
#define X_MIN 700.0
#define X_MAX 1300.0
#define Q_MIN 43.0
#define Q_MAX 57.0

int read_measurements(const char* file_name, double values[], int count);

double calculate_q(double x);

int print_status(int index, double x, double q);

