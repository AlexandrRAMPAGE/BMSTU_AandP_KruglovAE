// Лабораторная работа №5 «Двумерные массивы и функции»
// Вариант 13: циклический сдвиг элементов матрицы m x n
// по контурам вправо (по часовой стрелке) на k элементов
#include <QCoreApplication>
#include <QTextStream>
#include <QRandomGenerator>
#include <vector>

typedef std::vector<std::vector<int>> Matrix;

// Заполнение матрицы m x n случайными целыми числами от 10 до 99
Matrix MakeMatr(int m, int n)
{
    Matrix matr(m, std::vector<int>(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            matr[i][j] = QRandomGenerator::global()->bounded(10, 100);
    return matr;
}

// Вывод матрицы на экран
void PrintMatr(const Matrix &matr, QTextStream &out)
{
    for (size_t i = 0; i < matr.size(); ++i)
    {
        for (size_t j = 0; j < matr[i].size(); ++j)
            out << QString::asprintf("%4d", matr[i][j]);
        out << '\n';
    }
    out << '\n';
}

// Чтение элементов контура с номером layer в порядке обхода
// по часовой стрелке, начиная с левого верхнего угла контура
std::vector<int> ReadRing(const Matrix &matr, int layer)
{
    int top = layer, left = layer;
    int bottom = static_cast<int>(matr.size()) - 1 - layer;
    int right = static_cast<int>(matr[0].size()) - 1 - layer;
    std::vector<int> ring;

    for (int j = left; j <= right; ++j)          // верхняя строка
        ring.push_back(matr[top][j]);
    for (int i = top + 1; i <= bottom; ++i)      // правый столбец
        ring.push_back(matr[i][right]);
    if (top < bottom)
        for (int j = right - 1; j >= left; --j)  // нижняя строка
            ring.push_back(matr[bottom][j]);
    if (left < right)
        for (int i = bottom - 1; i > top; --i)   // левый столбец
            ring.push_back(matr[i][left]);
    return ring;
}

// Запись элементов контура обратно в матрицу в том же порядке обхода
void WriteRing(Matrix &matr, int layer, const std::vector<int> &ring)
{
    int top = layer, left = layer;
    int bottom = static_cast<int>(matr.size()) - 1 - layer;
    int right = static_cast<int>(matr[0].size()) - 1 - layer;
    int p = 0;

    for (int j = left; j <= right; ++j)
        matr[top][j] = ring[p++];
    for (int i = top + 1; i <= bottom; ++i)
        matr[i][right] = ring[p++];
    if (top < bottom)
        for (int j = right - 1; j >= left; --j)
            matr[bottom][j] = ring[p++];
    if (left < right)
        for (int i = bottom - 1; i > top; --i)
            matr[i][left] = ring[p++];
}

// Циклический сдвиг всех контуров матрицы на k элементов
void ShiftMatr(Matrix &matr, int k)
{
    int m = static_cast<int>(matr.size());
    int n = static_cast<int>(matr[0].size());
    int minSide = (m < n) ? m : n;
    int layers = (minSide + 1) / 2;  // количество контуров

    for (int layer = 0; layer < layers; ++layer)
    {
        std::vector<int> ring = ReadRing(matr, layer);
        int len = static_cast<int>(ring.size());
        std::vector<int> shifted(len);
        for (int p = 0; p < len; ++p)
            shifted[(p + k) % len] = ring[p];  // k может быть больше len
        WriteRing(matr, layer, shifted);
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTextStream in(stdin), out(stdout);

    out << "Лабораторная работа 5. Вариант 13\n";
    out << "Введите количество строк m и столбцов n (1-10): ";
    out.flush();
    int m = 0, n = 0;
    in >> m >> n;
    if (m < 1 || m > 10 || n < 1 || n > 10)
    {
        out << "Ошибка: размеры должны быть от 1 до 10\n";
        return 0;
    }

    out << "Введите величину сдвига k (k >= 0): ";
    out.flush();
    int k = -1;
    in >> k;
    if (k < 0)
    {
        out << "Ошибка: сдвиг должен быть неотрицательным\n";
        return 0;
    }

    Matrix myMatr = MakeMatr(m, n);
    out << "Исходная матрица:\n";
    PrintMatr(myMatr, out);

    ShiftMatr(myMatr, k);
    out << "Матрица после сдвига (k = " << k << "):\n";
    PrintMatr(myMatr, out);

    return 0;
}
