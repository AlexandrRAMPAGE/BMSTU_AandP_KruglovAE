// Лабораторная работа №4 «Одномерные массивы»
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

    cout << "Лабораторная работа 4. Вариант 13" << endl;

    int n;
    cout << "Количество элементов N (5-30): ";
    cin >> n;
    if (n > 30)
    {
        n = 30;
    }
    else if (n < 5)
    {
        n = 5;
    }

    double a, b;
    cout << "Введите границы диапазона A и B: ";
    cin >> a >> b;
    if (a > b)
    {
        // Чтобы диапазон был задан правильно, меняем границы местами
        double t = a;
        a = b;
        b = t;
    }

    // Формирование массива: случайные числа от -5.0 до 5.0
    double mas[30];
    for (int i = 0; i < n; i++)
    {
        mas[i] = -5.0 + 10.0 * rand() / RAND_MAX;
    }

    cout << fixed << setprecision(3);
    cout << "Исходный массив:" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(8) << mas[i];
        if ((i + 1) % 10 == 0 || i == n - 1)
        {
            cout << endl;  // по 10 чисел в строке
        }
    }

    // 1. Количество элементов в диапазоне [A, B]
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (mas[i] >= a && mas[i] <= b)
        {
            count++;
        }
    }

    // 2. Сумма элементов после максимального элемента
    int iMax = 0;
    for (int i = 1; i < n; i++)
    {
        if (mas[i] > mas[iMax])
        {
            iMax = i;
        }
    }
    double sum = 0;
    for (int i = iMax + 1; i < n; i++)
    {
        sum += mas[i];
    }

    cout << "1. Количество элементов в диапазоне [" << a << "; " << b
         << "]: " << count << endl;
    cout << "2. Максимальный элемент: " << mas[iMax]
         << " (номер " << iMax + 1 << ")" << endl;
    cout << "   Сумма элементов после максимального: " << sum << endl;

    // 3. Сортировка пузырьком по убыванию модулей
    for (int k = n - 1; k > 0; k--)
    {
        bool swapped = false;
        for (int i = 0; i < k; i++)
        {
            if (fabs(mas[i]) < fabs(mas[i + 1]))
            {
                double t = mas[i];
                mas[i] = mas[i + 1];
                mas[i + 1] = t;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;  // обменов не было, массив уже упорядочен
        }
    }

    cout << "3. Массив, упорядоченный по убыванию модулей:" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(8) << mas[i];
        if ((i + 1) % 10 == 0 || i == n - 1)
        {
            cout << endl;  // по 10 чисел в строке
        }
    }

    return 0;
}
