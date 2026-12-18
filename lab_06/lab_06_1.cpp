// Лабораторная работа №6 «Файлы». Вариант 13
// Часть 1: программа лабораторной работы №1 с вводом из файла
// lab1_in.txt и выводом таблицы результатов в файл lab1_out.txt
#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <cmath>

const double EPS = 1e-6;  // точность сравнения знаменателя с нулём

// Функция 1: z1 = (sin(a) + cos(2b - a)) / (cos(a) - sin(2b - a))
bool z1(double alpha, double beta, double &result)
{
    double gamma = 2 * beta - alpha;
    double denominator = std::cos(alpha) - std::sin(gamma);
    if (std::fabs(denominator) < EPS)
        return false;  // функция не определена
    result = (std::sin(alpha) + std::cos(gamma)) / denominator;
    return true;
}

// Функция 2: z2 = (1 + sin(2b)) / cos(2b)
bool z2(double beta, double &result)
{
    double denominator = std::cos(2 * beta);
    if (std::fabs(denominator) < EPS)
        return false;
    result = (1 + std::sin(2 * beta)) / denominator;
    return true;
}

// Значение функции в виде текста для таблицы
QString valueText(bool defined, double value)
{
    if (defined)
        return QString::asprintf("%11.6f", value);
    return QString("   не опр. ");
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QFile fin("lab1_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text))
        return 1;  // файл с исходными данными не найден
    QFile fout("lab1_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        fin.close();
        return 2;
    }

    QTextStream in(&fin);
    QTextStream out(&fout);

    out << "Лабораторная работа 1. Вариант 13\n";
    out << "+----------+----------+-------------+-------------+\n";
    out << "|  alpha   |   beta   |     z1      |     z2      |\n";
    out << "+----------+----------+-------------+-------------+\n";

    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith('#'))
            continue;  // пропускаем пустые строки и комментарии

        QTextStream ls(&line, QIODevice::ReadOnly);
        double alpha = 0, beta = 0;
        ls >> alpha >> beta;
        if (ls.status() != QTextStream::Ok)
            continue;  // строка не содержит двух чисел

        double r1 = 0, r2 = 0;
        bool ok1 = z1(alpha, beta, r1);
        bool ok2 = z2(beta, r2);

        out << QString::asprintf("| %8.4f | %8.4f |", alpha, beta)
            << " " << valueText(ok1, r1) << " |"
            << " " << valueText(ok2, r2) << " |\n";
    }
    out << "+----------+----------+-------------+-------------+\n";

    fin.close();
    fout.close();
    return 0;
}
