// Лабораторная работа №6 «Файлы». Вариант 13
// Часть 3: программа лабораторной работы №5 с вводом матрицы из файла
// lab5_in.txt и выводом результата в файл lab5_out.txt
#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <vector>

typedef std::vector<std::vector<int>> Matrix;

// Запись матрицы в файл
void writeMatr(QTextStream &out, const Matrix &matr)
{
    for (size_t i = 0; i < matr.size(); ++i)
    {
        for (size_t j = 0; j < matr[i].size(); ++j)
            out << QString::asprintf("%5d", matr[i][j]);
        out << '\n';
    }
}

// Чтение матрицы m x n из файла; возвращает false,
// если файл закончился раньше или в нём встретилось не число
bool readMatr(QTextStream &in, Matrix &matr, int m, int n)
{
    matr.assign(m, std::vector<int>(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
        {
            if (in.atEnd())
                return false;
            in >> matr[i][j];
            if (in.status() != QTextStream::Ok)
                return false;
        }
    return true;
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

    QFile fin("lab5_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text))
        return 1;
    QTextStream in(&fin);

    // Формат файла: строка-комментарий, строка "m n k",
    // строка-комментарий, затем m строк по n целых чисел
    in.readLine();
    int m = 0, n = 0, k = -1;
    in >> m >> n >> k;
    in.readLine();
    in.readLine();

    QFile fout("lab5_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        fin.close();
        return 2;
    }
    QTextStream out(&fout);
    out << "Лабораторная работа 5. Вариант 13\n";

    if (m < 1 || m > 10 || n < 1 || n > 10 || k < 0)
    {
        out << "Ошибка: размеры должны быть от 1 до 10, сдвиг k >= 0\n";
        fin.close();
        fout.close();
        return 0;
    }

    Matrix myMatr;
    bool ok = readMatr(in, myMatr, m, n);
    fin.close();
    if (!ok)
    {
        out << "Ошибка: в файле не хватает элементов матрицы\n";
        fout.close();
        return 0;
    }

    out << "# Исходная матрица " << m << " x " << n << ":\n";
    writeMatr(out, myMatr);
    ShiftMatr(myMatr, k);
    out << "#\n";
    out << "# Матрица после сдвига (k = " << k << "):\n";
    writeMatr(out, myMatr);

    fout.close();
    return 0;
}
