#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <windows.h>

#define N 10
#define M 100

float preobrazovanie(float znachenie);
float vychSrednego(float* massiv, int razmer);
double funkciya(double x);
double nakoplenie(double* massiv, int razmer, int znak, int* kol);

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    float ishodniyMassiv[N], noviyMassiv[N], vvod, srednee;
    double massivY[M], a = 0.1, b = 2.2;
    double shag, summaPolozh, summaOtr, x;
    int i, kolPolozh, kolOtr;

    printf("Задание 1\n");

    for (i = 0; i < N; i++)
    {
        printf("a[%d] = ", i + 1);
        scanf("%f", &vvod);
        ishodniyMassiv[i] = vvod;
    }

    for (i = 0; i < N; i++)
        noviyMassiv[i] = preobrazovanie(ishodniyMassiv[i]);

    printf("| индекс | исходное значение | новое значение |\n");

    for (i = 0; i < N; i++)
        printf("| %6d | %17.2f | %14.2f |\n",
            i, ishodniyMassiv[i], noviyMassiv[i]);

    srednee = vychSrednego(ishodniyMassiv, N);

    printf("Среднее арифметическое = %.3f\n", srednee);

    printf("\nЗадание 2\n");

    shag = (b - a) / (M - 1);

    for (i = 0; i < M; i++)
    {
        x = a + i * shag;
        massivY[i] = funkciya(x);
    }

    summaPolozh = nakoplenie(massivY, M, 1, &kolPolozh);
    summaOtr = nakoplenie(massivY, M, -1, &kolOtr);

    if (kolPolozh > 0)
        printf("Массив y: сумма положительных = %.4lf, "
            "сумма отрицательных = %.4lf, "
            "количество положительных = %d, "
            "количество отрицательных = %d, "
            "среднее положительных = %.4lf\n",
            summaPolozh, summaOtr,
            kolPolozh, kolOtr,
            summaPolozh / kolPolozh);
    else
        printf("Положительных элементов нет\n");

    return 0;
}

float preobrazovanie(float znachenie)
{
    return 2 * znachenie;
}

float vychSrednego(float* massiv, int razmer)
{
    float summa = 0;
    int i;

    for (i = 0; i < razmer; i++)
        summa += massiv[i];

    return summa / razmer;
}

double funkciya(double x)
{
    return x * x - cos(x + 1) * cos(x + 1);
}

double nakoplenie(double* massiv, int razmer, int znak, int* kol)
{
    double summa = 0;
    int i;

    *kol = 0;

    for (i = 0; i < razmer; i++)
        if (massiv[i] * znak > 0)
        {
            summa += massiv[i];
            (*kol)++;
        }

    return summa;
}
