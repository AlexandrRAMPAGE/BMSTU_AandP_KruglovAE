// Лабораторная работа №6 «Файлы». Вариант 13
// Часть 2: программа лабораторной работы №4 с вводом массива из файла
// lab4_in.txt и выводом результатов в файл lab4_out.txt
#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <cmath>

const int MAX_N = 30;  // наибольшее количество элементов массива

// Запись массива в файл по 10 чисел в строке
void writeArray(QTextStream &out, const double mas[], int n)
{
    for (int i = 0; i < n; i++)
    {
        out << QString::asprintf("%8.3f", mas[i]);
        if ((i + 1) % 10 == 0 || i == n - 1)
            out << '\n';
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QFile fin("lab4_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text))
        return 1;
    QTextStream in(&fin);

    // Формат файла: строка-комментарий, строка "N A B",
    // строка-комментарий, затем N элементов массива
    in.readLine();
    int n = 0;
    double a = 0, b = 0;
    in >> n >> a >> b;
    in.readLine();  // дочитываем строку с N, A, B
    in.readLine();  // пропускаем второй комментарий

    if (n < 1 || n > MAX_N)
    {
        fin.close();
        return 2;  // недопустимое количество элементов
    }
    if (a > b)
    {
        double t = a;
        a = b;
        b = t;
    }

    double mas[MAX_N];
    int count = 0;  // сколько элементов удалось прочитать
    while (count < n && !in.atEnd())
    {
        in >> mas[count];
        if (in.status() != QTextStream::Ok)
            break;  // в файле не число или файл закончился
        count++;
    }
    fin.close();
    n = count;  // работаем с фактически прочитанными элементами

    QFile fout("lab4_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text))
        return 3;
    QTextStream out(&fout);

    out << "Лабораторная работа 4. Вариант 13\n";
    out << "Прочитано элементов: " << n << '\n';
    if (n == 0)
    {
        out << "Массив пуст\n";
        fout.close();
        return 0;
    }
    out << "Исходный массив:\n";
    writeArray(out, mas, n);

    // 1. Количество элементов в диапазоне [A, B]
    int inRange = 0;
    for (int i = 0; i < n; i++)
        if (mas[i] >= a && mas[i] <= b)
            inRange++;

    // 2. Сумма элементов после максимального элемента
    int iMax = 0;
    for (int i = 1; i < n; i++)
        if (mas[i] > mas[iMax])
            iMax = i;
    double sum = 0;
    for (int i = iMax + 1; i < n; i++)
        sum += mas[i];

    out << QString::asprintf("1. Количество элементов в диапазоне "
                             "[%.3f; %.3f]: %d\n", a, b, inRange);
    out << QString::asprintf("2. Максимальный элемент: %.3f (номер %d)\n",
                             mas[iMax], iMax + 1);
    out << QString::asprintf("   Сумма элементов после максимального: "
                             "%.3f\n", sum);

    // 3. Сортировка пузырьком по убыванию модулей
    for (int k = n - 1; k > 0; k--)
    {
        bool swapped = false;
        for (int i = 0; i < k; i++)
        {
            if (std::fabs(mas[i]) < std::fabs(mas[i + 1]))
            {
                double t = mas[i];
                mas[i] = mas[i + 1];
                mas[i + 1] = t;
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }

    out << "3. Массив, упорядоченный по убыванию модулей:\n";
    writeArray(out, mas, n);

    fout.close();
    return 0;
}
