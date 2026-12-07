#include "pch.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <stdexcept>
#include "FunctionSolver.h"

using namespace std;

int main()
{
    int n;
    double a, b, h;

    try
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

        char answer;
        cout << "Save the results to a file? (y/n): ";
        cin >> answer;
        bool toFile = (answer == 'y' || answer == 'Y');

        ofstream fout;
        if (toFile)
        {
            fout.open("result.txt");
            if (!fout.is_open())
            {
                throw runtime_error("Error! Could not create the file.");
            }
        }

        cout << "\nResults" << endl;
        int count = countSteps(a, b, h);
        for (int k = 0; k < count; k++)
        {
            double x = a + k * h;
            string line = formatLine(x, calcY(x, n));
            cout << line << endl;
            if (toFile)
            {
                fout << line << endl;
            }
        }

        cout << fixed << setprecision(3);
        cout << "\nMin y = " << findMinY(a, b, h, n) << endl;
        cout << "Max y = " << findMaxY(a, b, h, n) << endl;

        if (toFile)
        {
            fout.close();
            cout << "\nThe results have been written to the file result.txt" << endl;
        }
    }
    catch (const invalid_argument& ex)   // некоректні значення n, a, b, h
    {
        cout << ex.what() << endl;
        return -1;
    }
    catch (const runtime_error& ex)      // помилка введення або роботи з файлом
    {
        cout << ex.what() << endl;
        return -2;
    }
    catch (...)
    {
        cout << "Unknown error" << endl;
        return -3;
    }

    cout << endl;
    system("pause");
    return 0;
}