// Лабораторная работа №1 «Линейные программы». Вариант 13
#include <iostream>
#include <cmath>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    cout << "Лабораторная работа 1. Вариант 13" << endl;

    double alpha, beta;
    cout << "Введите значение alpha (в радианах): ";
    cin >> alpha;
    cout << "Введите значение beta (в радианах): ";
    cin >> beta;

    // Функция 1: z1 = (sin(a) + cos(2b - a)) / (cos(a) - sin(2b - a))
    double gamma = 2 * beta - alpha;
    double denominator1 = cos(alpha) - sin(gamma);
    if (fabs(denominator1) < 1e-6)
    {
        cout << "Функция 1 не определена для заданных параметров" << endl;
    }
    else
    {
        double z1 = (sin(alpha) + cos(gamma)) / denominator1;
        cout << "z1 = " << z1 << endl;
    }

    // Функция 2: z2 = (1 + sin(2b)) / cos(2b)
    double denominator2 = cos(2 * beta);
    if (fabs(denominator2) < 1e-6)
    {
        cout << "Функция 2 не определена для заданных параметров" << endl;
    }
    else
    {
        double z2 = (1 + sin(2 * beta)) / denominator2;
        cout << "z2 = " << z2 << endl;
    }

    return 0;
}
