// Лабораторная работа «Рекурсивные алгоритмы»
// Вариант 13 (по журналу), индивидуальное задание — вариант 1
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <chrono>
#include <utility>
#include <iomanip>

using namespace std;

const int MAX_FACTORIAL_N = 20;   // 21! уже не помещается в long long
const int MAX_HANOI_DISKS = 10;   // 2^10 - 1 = 1023 хода
const int MAX_ARRAY_SIZE = 100;   // наибольший размер массива для варианта
const int BENCH_RUNS = 5;         // количество прогонов при замере времени
const int RANDOM_MAX_VALUE = 1000000;
const unsigned RANDOM_SEED = 42;
const char INPUT_FILE[] = "lab7_in.txt";

// ---------- Задача 1. Рекурсивные вычисления ----------

long long factorial(int n)
{
    if (n <= 1)
        return 1;                    // базовый случай: 0! = 1! = 1
    return n * factorial(n - 1);     // рекурсивный случай: n! = n * (n-1)!
}

int digitSum(long long x)
{
    if (x < 10)
        return static_cast<int>(x);  // базовый случай: одна цифра
    return static_cast<int>(x % 10) + digitSum(x / 10);
}

// ---------- Задача 2. Ханойские башни ----------

// Перенос n дисков со стержня from на стержень to через стержень via.
// Возвращает количество сделанных ходов.
long long hanoi(int n, int from, int to, int via)
{
    if (n == 0)
        return 0;                                  // дисков нет — ходов нет
    // n-1 дисков на вспомогательный стержень
    long long moves = hanoi(n - 1, from, via, to);
    // самый большой диск на целевой стержень
    cout << "  " << from << " -> " << to << endl;
    moves += 1;
    moves += hanoi(n - 1, via, to, from);          // n-1 дисков на целевой
    return moves;
}

// ---------- Задача 3. Быстрая сортировка (схема Ломуто) ----------

int partitionLomuto(vector<int> &a, int left, int right)
{
    int pivot = a[right];            // опорный элемент — последний
    int border = left - 1;           // конец части «не больше опорного»
    for (int j = left; j < right; ++j)
        if (a[j] <= pivot)
            swap(a[++border], a[j]);
    swap(a[border + 1], a[right]);   // опорный элемент встаёт на своё место
    return border + 1;
}

void quickSort(vector<int> &a, int left, int right)
{
    if (left >= right)
        return;                      // базовый случай: 0 или 1 элемент
    int p = partitionLomuto(a, left, right);
    quickSort(a, left, p - 1);
    quickSort(a, p + 1, right);
}

// Сортировка выбором — итерационный алгоритм для сравнения
void selectionSort(vector<int> &a)
{
    int n = static_cast<int>(a.size());
    for (int i = 0; i < n - 1; ++i)
    {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIdx])
                minIdx = j;
        swap(a[i], a[minIdx]);
    }
}

// Проверка упорядоченности. Сделана циклом: рекурсия глубиной 20000
// вызовов могла бы переполнить стек
bool isSorted(const vector<int> &a)
{
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] > a[i])
            return false;
    return true;
}

// Рекурсивный вывод элементов массива начиная с позиции i
void printArray(const vector<int> &a, size_t i = 0)
{
    if (i >= a.size())
    {
        cout << endl;
        return;
    }
    cout << a[i] << ' ';
    printArray(a, i + 1);
}

// Среднее время сортировки (мс) за BENCH_RUNS прогонов
double measureSort(bool useQuickSort, int n, mt19937 &gen)
{
    uniform_int_distribution<int> dist(0, RANDOM_MAX_VALUE);
    double totalMs = 0;
    for (int run = 0; run < BENCH_RUNS; ++run)
    {
        vector<int> a(n);
        for (int &value : a)
            value = dist(gen);

        auto start = chrono::steady_clock::now();
        if (useQuickSort)
            quickSort(a, 0, n - 1);
        else
            selectionSort(a);
        auto finish = chrono::steady_clock::now();

        if (!isSorted(a))
            cout << "ОШИБКА: массив не отсортирован" << endl;
        totalMs += chrono::duration<double, milli>(finish - start).count();
    }
    return totalMs / BENCH_RUNS;
}

// ---------- Индивидуальное задание (вариант 1) ----------

// Рекурсивный ввод count элементов массива начиная с позиции i
bool readArray(vector<double> &a, size_t i = 0)
{
    if (i >= a.size())
        return true;
    if (!(cin >> a[i]))
        return false;
    return readArray(a, i + 1);
}

// Сумма элементов по схеме «первый элемент + сумма остальных»
double arraySum(const vector<double> &a, size_t i = 0)
{
    if (i == a.size() - 1)
        return a[i];                 // базовый случай: один элемент
    return a[i] + arraySum(a, i + 1);
}

int main()
{
    cout << "Лабораторная работа «Рекурсивные алгоритмы». "
         << "Вариант 13" << endl;

    // Задача 1а. Факториал
    cout << endl << "Задача 1. Рекурсивные вычисления" << endl;
    int n;
    cout << "Введите n (0 <= n <= " << MAX_FACTORIAL_N << "): ";
    if (!(cin >> n) || n < 0 || n > MAX_FACTORIAL_N)
    {
        cout << "Некорректный ввод" << endl;
        return 1;
    }
    cout << n << "! = " << factorial(n) << endl;

    // Задача 1б. Сумма цифр
    long long x;
    cout << "Введите натуральное число: ";
    if (!(cin >> x) || x <= 0)
    {
        cout << "Некорректный ввод" << endl;
        return 1;
    }
    cout << "Сумма цифр числа " << x << " = " << digitSum(x) << endl;

    // Задача 2. Ханойские башни
    cout << endl << "Задача 2. Ханойские башни" << endl;
    int disks;
    cout << "Введите количество дисков (1-" << MAX_HANOI_DISKS << "): ";
    if (!(cin >> disks) || disks < 1 || disks > MAX_HANOI_DISKS)
    {
        cout << "Некорректный ввод" << endl;
        return 1;
    }
    long long moves = hanoi(disks, 1, 3, 2);
    long long expected = (1LL << disks) - 1;   // 2^n - 1
    cout << "Всего ходов: " << moves << " (ожидалось 2^n - 1 = " << expected
         << ")" << endl;

    // Индивидуальное задание: сумма и среднее элементов массива
    cout << endl << "Вариант 1. Сумма и среднее элементов массива" << endl;
    int size;
    cout << "Введите количество элементов (1-" << MAX_ARRAY_SIZE << "): ";
    if (!(cin >> size) || size < 1 || size > MAX_ARRAY_SIZE)
    {
        cout << "Некорректный ввод" << endl;
        return 1;
    }
    vector<double> numbers(size);
    cout << "Введите элементы: ";
    if (!readArray(numbers))
    {
        cout << "Некорректный ввод" << endl;
        return 1;
    }
    double sum = arraySum(numbers);
    cout << "Сумма = " << sum << ", среднее = " << sum / size << endl;

    // Задача 3. Быстрая сортировка массива из файла
    cout << endl << "Задача 3. Быстрая сортировка" << endl;
    ifstream fin(INPUT_FILE);
    int fileSize = 0;
    if (!fin || !(fin >> fileSize) || fileSize < 1)
    {
        cout << "Не удалось прочитать файл " << INPUT_FILE << endl;
        return 1;
    }
    vector<int> fileArray;
    int value;
    while (static_cast<int>(fileArray.size()) < fileSize && fin >> value)
        fileArray.push_back(value);
    fin.close();
    if (static_cast<int>(fileArray.size()) < fileSize)
        cout << "В файле меньше чисел, чем указано: прочитано "
             << fileArray.size() << endl;
    if (fileArray.empty())
        return 1;

    cout << "Массив из файла:     ";
    printArray(fileArray);
    quickSort(fileArray, 0, static_cast<int>(fileArray.size()) - 1);
    cout << "После сортировки:    ";
    printArray(fileArray);
    cout << "Проверка isSorted: " << (isSorted(fileArray) ? "да" : "нет")
         << endl;

    // Замер времени: quickSort и сортировка выбором
    cout << endl << "Среднее время сортировки (мс), прогонов: "
         << BENCH_RUNS << endl;
    cout << "     N | quickSort | выбором" << endl;
    mt19937 gen(RANDOM_SEED);
    for (int benchSize : {1000, 5000, 20000})
    {
        double quickMs = measureSort(true, benchSize, gen);
        double selectMs = measureSort(false, benchSize, gen);
        cout << fixed << setprecision(3) << setw(6) << benchSize << " | "
             << setw(9) << quickMs << " | " << setw(8) << selectMs << endl;
    }
    return 0;
}
