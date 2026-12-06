#include "pch.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <limits>

using namespace std;


// чи користувач ввів число
void checkValidInput(istream& in)
{
    if (in.fail())
    {
        throw "Incorrect input";
    }
}

// n має бути не менше 2
void checkValidParams(int n)
{
    if (n < 2)
    {
        throw "Input correct data: n must be >= 2";
    }
}

// b не може бути меншим за a
void checkValidInterval(double a, double b)
{
    if (b < a)
    {
        throw "Input correct data: b must be >= a";
    }
}

// крок h має бути більше нуля
void checkValidStep(double h)
{
    if (h <= 0)
    {
        throw "Input correct data: h must be > 0";
    }
}

// обчислення заданих n та x
double calcY(double x, int n)
{
    double y = 0;
    if (x < 0)
    {
        for (int i = 1; i <= n - 1; i++)
            for (int j = 1; j <= n; j++)
                y += (x - i + j);
    }
    else
    {
        for (int i = 1; i <= n - 1; i++)
            y += x / i;
    }
    return y;
}

void readFromKeyboard(int& n, double& a, double& b, double& h)
{
    cout << "Enter n (n >= 2): ";
    cin >> n;
    checkValidInput(cin);
    checkValidParams(n);

    cout << "Enter the start of the interval a: ";
    cin >> a;
    checkValidInput(cin);

    cout << "Enter the end of the interval b (b >= a): ";
    cin >> b;
    checkValidInput(cin);
    checkValidInterval(a, b);

    cout << "Enter h (h > 0): ";
    cin >> h;
    checkValidInput(cin);
    checkValidStep(h);
}

void readFromFile(int& n, double& a, double& b, double& h)
{
    ifstream fin("input.txt");
    if (!fin.is_open())
    {
        throw "Error! Could not open the file input.txt";
    }

    fin >> n >> a >> b >> h;
    checkValidInput(fin);
    checkValidParams(n);
    checkValidInterval(a, b);
    checkValidStep(h);
    fin.close();
}

int main()
{
    try
    {
        char again;
        do
        {
            int n;
            double a, b, h;

            //  вибір джерела вхідних даних
            int source;
            cout << "Input data from: 1 - keyboard, 2 - file input.txt: ";
            cin >> source;
            checkValidInput(cin);

            if (source == 2)
                readFromFile(n, a, b, h);
            else
                readFromKeyboard(n, a, b, h);

            // вибір режиму запису: 0 - не писати, 1 - перезапис, 2 - дописування
            int mode;
            cout << "Save the results to a file? (0 - no, 1 - overwrite, 2 - append): ";
            cin >> mode;
            checkValidInput(cin);

            ofstream fout;
            bool toFile = (mode == 1 || mode == 2);
            if (toFile)
            {
                if (mode == 2)
                    fout.open("result.txt", ios::app);   //  дописування в кінець файлу
                else
                    fout.open("result.txt");

                if (!fout.is_open())
                {
                    cout << "Error! Could not create the file." << endl;
                    toFile = false;
                }
                else
                {
                    fout << "n = " << n << ", interval [" << a << "; " << b
                        << "], step h = " << h << endl;
                    fout << fixed << setprecision(3);
                }
            }

            cout << fixed << setprecision(3);
            cout << "\nResults" << endl;

            //  змінні для статистики
            double minY = 0, maxY = 0, minX = 0, maxX = 0, sumY = 0;
            int count = 0;

            for (int k = 0; a + k * h <= b + 1e-9; k++)
            {
                double x = a + k * h;
                double y = calcY(x, n);

                cout << "x = " << x << ";  y = " << y << endl;
                if (toFile)
                {
                    fout << "x = " << x << ";  y = " << y << endl;
                }

                //  оновлення статистики
                if (count == 0 || y < minY) { minY = y; minX = x; }
                if (count == 0 || y > maxY) { maxY = y; maxX = x; }
                sumY += y;
                count++;
            }

            //  виведення статистики
            cout << "\nStatistics:" << endl;
            cout << "Number of values: " << count << endl;
            cout << "Min y = " << minY << " (x = " << minX << ")" << endl;
            cout << "Max y = " << maxY << " (x = " << maxX << ")" << endl;
            cout << "Average y = " << sumY / count << endl;

            if (toFile)
            {
                fout << "Min y = " << minY << " (x = " << minX << ")" << endl;
                fout << "Max y = " << maxY << " (x = " << maxX << ")" << endl;
                fout << "Average y = " << sumY / count << endl;
                fout << "----------------------------" << endl;   // розділювач для режиму дописування
                fout.close();
                cout << "\nThe results have been written to the file result.txt" << endl;
            }

            //  можливість повторного розрахунку
            cout << "\nRepeat the calculation? (y/n): ";
            cin >> again;
            cout << endl;
        } while (again == 'y' || again == 'Y');
    }
    catch (const char* ex)
    {
        cout << ex << endl;
        return -1;
    }
    catch (...)
    {
        cout << "Unknown error" << endl;
        return -2;
    }

    system("pause");
    return 0;
}