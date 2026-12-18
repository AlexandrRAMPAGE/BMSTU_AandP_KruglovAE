// Лабораторная работа «Алгоритмы сортировки»
// Вариант 13 (по журналу), индивидуальное задание — вариант 1:
// сортировка массива строк по алфавиту
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <utility>

using namespace std;

const int BENCH_RUNS = 5;                   // прогонов каждого алгоритма
const int BENCH_SIZES[] = {1000, 5000, 20000, 50000};
const int RANDOM_MAX_VALUE = 1000000;       // числа от 0 до 1 000 000
const int MIN_WORD_LENGTH = 3;              // длина случайных слов
const int MAX_WORD_LENGTH = 10;
const double SHUFFLED_SHARE = 0.01;         // переставляется 1 % элементов
const unsigned BASE_SEED = 2026;

// ---------- Алгоритмы сортировки (шаблоны: int, double, string) ----------

template <typename T>
void selectionSort(vector<T> &a)
{
    int n = static_cast<int>(a.size());
    for (int i = 0; i < n - 1; ++i)
    {
        int minIdx = i;     // позиция минимума в неотсортированной части
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIdx])
                minIdx = j;
        if (minIdx != i)
            swap(a[i], a[minIdx]);
    }
}

template <typename T>
void bubbleSort(vector<T> &a)
{
    int n = static_cast<int>(a.size());
    bool swapped = true;
    for (int pass = 0; swapped && pass < n - 1; ++pass)
    {
        swapped = false;    // обменов в этом проходе пока не было
        for (int j = 0; j < n - 1 - pass; ++j)
            if (a[j + 1] < a[j])
            {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
    }
}

template <typename T>
void insertionSort(vector<T> &a)
{
    int n = static_cast<int>(a.size());
    for (int i = 1; i < n; ++i)
    {
        T key = move(a[i]);                 // элемент, который вставляем
        int j = i - 1;
        while (j >= 0 && key < a[j])  // сдвигаем большие элементы вправо
        {
            a[j + 1] = move(a[j]);
            --j;
        }
        a[j + 1] = move(key);
    }
}

template <typename T>
bool isSorted(const vector<T> &a)
{
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i] < a[i - 1])
            return false;
    return true;
}

// ---------- Ввод и вывод ----------

// Формат: сначала количество элементов, затем сами элементы
template <typename T>
bool readArray(istream &in, vector<T> &a)
{
    int count = -1;
    if (!(in >> count) || count < 0)
        return false;
    a.resize(count);
    for (T &value : a)
        if (!(in >> value))
            return false;
    return true;
}

template <typename T>
void printArray(const vector<T> &a)
{
    for (const T &value : a)
        cout << value << ' ';
    cout << endl;
}

// Сортирует копию массива каждым из трёх алгоритмов и выводит результат
template <typename T>
void sortAndShow(const vector<T> &source)
{
    cout << "Исходный массив:  ";
    printArray(source);

    const char *names[] = {"Выбором:  ", "Пузырьком:", "Вставками:"};
    void (*sorts[])(vector<T> &) = {selectionSort<T>, bubbleSort<T>,
                                    insertionSort<T>};
    for (int k = 0; k < 3; ++k)
    {
        vector<T> a = source;
        sorts[k](a);
        cout << names[k] << "       ";
        printArray(a);
        cout << "  isSorted: " << (isSorted(a) ? "да" : "нет") << endl;
    }
}

// Ввод массива выбранного типа из потока и сортировка
template <typename T>
void processInput(istream &in)
{
    vector<T> a;
    if (!readArray(in, a))
    {
        cout << "Некорректные данные" << endl;
        return;
    }
    sortAndShow(a);
}

void processByType(istream &in, int type)
{
    if (type == 1)
        processInput<int>(in);
    else if (type == 2)
        processInput<double>(in);
    else if (type == 3)
        processInput<string>(in);
    else
        cout << "Неизвестный тип данных" << endl;
}

// ---------- Генерация массивов ----------

vector<int> randomIntArray(int n, mt19937 &gen)
{
    uniform_int_distribution<int> dist(0, RANDOM_MAX_VALUE);
    vector<int> a(n);
    for (int &value : a)
        value = dist(gen);
    return a;
}

vector<string> randomStringArray(int n, mt19937 &gen)
{
    uniform_int_distribution<int> lengthDist(MIN_WORD_LENGTH,
                                             MAX_WORD_LENGTH);
    uniform_int_distribution<int> letterDist('a', 'z');
    vector<string> a(n);
    for (string &word : a)
    {
        int length = lengthDist(gen);
        for (int i = 0; i < length; ++i)
            word += static_cast<char>(letterDist(gen));
    }
    return a;
}

// Почти отсортированный массив: отсортированный, в котором переставлено
// около 1 % элементов. std::sort используется только для подготовки данных
template <typename T>
void makeNearlySorted(vector<T> &a, mt19937 &gen)
{
    sort(a.begin(), a.end());
    int n = static_cast<int>(a.size());
    // каждый обмен перемещает 2 элемента
    int swaps = static_cast<int>(n * SHUFFLED_SHARE / 2);
    uniform_int_distribution<int> indexDist(0, n - 1);
    for (int k = 0; k < swaps; ++k)
        swap(a[indexDist(gen)], a[indexDist(gen)]);
}

// ---------- Замеры времени ----------

template <typename T>
double timeSort(void (*sortFn)(vector<T> &), const vector<T> &source)
{
    vector<T> a = source;   // все алгоритмы сортируют одинаковые данные
    auto start = chrono::steady_clock::now();
    sortFn(a);
    auto finish = chrono::steady_clock::now();
    if (!isSorted(a))
    {
        cerr << "ОШИБКА: массив не отсортирован!" << endl;
        exit(1);
    }
    return chrono::duration<double, milli>(finish - start).count();
}

// Таблица среднего времени для одного типа данных и одного вида массива
template <typename T>
void benchmark(const string &title, vector<T> (*generate)(int, mt19937 &),
               bool nearly)
{
    cout << endl << title << endl;
    cout << "     n |  выбором, мс | пузырьком, мс | вставками, мс" << endl;
    cout << "-------+--------------+---------------+--------------" << endl;
    for (int n : BENCH_SIZES)
    {
        double total[3] = {0, 0, 0};
        for (int run = 0; run < BENCH_RUNS; ++run)
        {
            // свежие данные в каждом прогоне
            mt19937 gen(BASE_SEED + run * 1000 + n);
            vector<T> source = generate(n, gen);
            if (nearly)
                makeNearlySorted(source, gen);
            total[0] += timeSort(selectionSort<T>, source);
            total[1] += timeSort(bubbleSort<T>, source);
            total[2] += timeSort(insertionSort<T>, source);
        }
        cout << fixed << setprecision(2) << setw(6) << n << " | "
             << setw(12) << total[0] / BENCH_RUNS << " | "
             << setw(13) << total[1] / BENCH_RUNS << " | "
             << setw(13) << total[2] / BENCH_RUNS << endl;
    }
}

void runBenchmarks()
{
    cout << "Среднее время по " << BENCH_RUNS << " прогонам" << endl;
    benchmark<int>("Целые числа, случайный массив", randomIntArray, false);
    benchmark<int>("Целые числа, почти отсортированный массив",
                   randomIntArray, true);
    benchmark<string>("Строки, случайный массив", randomStringArray, false);
    benchmark<string>("Строки, почти отсортированный массив",
                      randomStringArray, true);
}

int main()
{
    cout << "Лабораторная работа «Алгоритмы сортировки». "
         << "Вариант 13" << endl;
    cout << "1 - ввод массива с клавиатуры" << endl;
    cout << "2 - ввод массива из файла" << endl;
    cout << "3 - замеры времени" << endl;
    cout << "Выберите режим: ";
    int mode = 0;
    cin >> mode;

    if (mode == 1 || mode == 2)
    {
        cout << "Тип элементов (1 - int, 2 - double, 3 - строки): ";
        int type = 0;
        cin >> type;
        if (mode == 1)
        {
            cout << "Введите количество элементов и сами элементы: ";
            processByType(cin, type);
        }
        else
        {
            cout << "Имя файла: ";
            string fileName;
            cin >> fileName;
            ifstream fin(fileName);
            if (!fin)
            {
                cout << "Не удалось открыть файл " << fileName << endl;
                return 1;
            }
            processByType(fin, type);
            fin.close();
        }
    }
    else if (mode == 3)
    {
        runBenchmarks();
    }
    else
    {
        cout << "Неизвестный режим" << endl;
    }
    return 0;
}
