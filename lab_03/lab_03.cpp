// Лабораторная работа №3 «Организация циклов»
// Вариант 13
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    setlocale(LC_ALL, "RU");
    srand(time(0));

    cout << "Лабораторная работа 3. Вариант 13" << endl;

    // Задание 1. Таблица значений функции из лабораторной работы 2
    cout << endl << "Задание 1. Таблица значений функции" << endl;

    double xStart, xEnd, dx;
    cout << "Введите Xнач, Xкон и шаг dx: ";
    cin >> xStart >> xEnd >> dx;

    if (dx <= 0 || xStart > xEnd)
    {
        cout << "Ошибка: должно быть dx > 0 и Xнач <= Xкон" << endl;
        return 0;
    }

    cout << "+----------+----------+" << endl;
    cout << "|    x     |    y     |" << endl;
    cout << "+----------+----------+" << endl;
    cout << fixed << setprecision(3);

    double x = xStart;
    while (x <= xEnd + 1e-9)
    {
        double y;
        if (x < -3)
        {
            y = x + 3;
        }
        else if (x <= 0)
        {
            y = sqrt(9 - x * x);
        }
        else if (x <= 6)
        {
            y = -0.5 * x + 3;
        }
        else
        {
            y = x - 6;
        }
        cout << "|" << setw(9) << x << " |" << setw(9) << y << " |" << endl;
        x += dx;
    }
    cout << "+----------+----------+" << endl;

    // Задание 2. Десять случайных выстрелов по мишени
    cout << endl << "Задание 2. Стрельба по мишени" << endl;

    double r1, r2;
    cout << "Введите радиусы R1 и R2 (0 < R1 < R2): ";
    cin >> r1 >> r2;

    if (r1 <= 0 || r2 <= r1)
    {
        cout << "Ошибка: должно быть 0 < R1 < R2" << endl;
        return 0;
    }

    cout << setprecision(2);
    for (int i = 1; i <= 10; i++)
    {
        // Случайные координаты в квадрате [-R2, R2] x [-R2, R2]
        double px = -r2 + 2 * r2 * rand() / RAND_MAX;
        double py = -r2 + 2 * r2 * rand() / RAND_MAX;
        double d2 = px * px + py * py;

        bool inQuarter = (px <= 0) && (py >= 0) && (d2 <= r1 * r1);
        bool inRing = (px >= 0) && (py <= 0)
                      && (d2 >= r1 * r1) && (d2 <= r2 * r2);

        cout << "Выстрел " << setw(2) << i << ": X = " << setw(6) << px
             << ", Y = " << setw(6) << py << " - ";
        if (inQuarter || inRing)
        {
            cout << "попадание" << endl;
        }
        else
        {
            cout << "промах" << endl;
        }
    }

    // Задание 3. Функция exp(-x^2), заданная степенным рядом
    cout << endl << "Задание 3. Ряд для exp(-x^2)" << endl;

    double eps;
    cout << "Введите Xнач, Xкон, шаг dx и точность eps: ";
    cin >> xStart >> xEnd >> dx >> eps;

    if (dx <= 0 || xStart > xEnd || eps <= 0)
    {
        cout << "Ошибка: должно быть dx > 0, Xнач <= Xкон, eps > 0" << endl;
        return 0;
    }

    cout << "+----------+------------+------------+-----+" << endl;
    cout << "|    x     | exp(-x^2)  |  по ряду   |  n  |" << endl;
    cout << "+----------+------------+------------+-----+" << endl;

    x = xStart;
    while (x <= xEnd + 1e-9)
    {
        double a = 1;    // текущий член ряда, a0 = 1
        double sum = 0;  // сумма ряда
        int n = 0;       // количество просуммированных членов

        do
        {
            sum += a;
            n++;
            a = a * (-x * x) / n;  // рекуррентная формула
        } while (fabs(a) >= eps);

        cout << "|" << setw(9) << setprecision(3) << x
             << " |" << setw(11) << setprecision(6) << exp(-x * x)
             << " |" << setw(11) << sum
             << " |" << setw(4) << n << " |" << endl;
        x += dx;
    }
    cout << "+----------+------------+------------+-----+" << endl;

    return 0;
}
