#include "pch.h"
#include <filesystem>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

// чи користувач ввів число (а не букви)
void checkValidInput()
{
	if (cin.fail())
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

int main()
{
	int n;
	double a, b, h;

	try
	{
		cout << "Enter n (n >= 2): ";
		cin >> n;
		checkValidInput();
		checkValidParams(n);

		cout << "Enter the start of the interval a: ";
		cin >> a;
		checkValidInput();

		cout << "Enter the end of the interval b (b >= a): ";
		cin >> b;
		checkValidInput();
		checkValidInterval(a, b);

		cout << "Enter h (h > 0): ";
		cin >> h;
		checkValidInput();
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
		for (int k = 0; a + k * h <= b + 1e-9; k++)
		{
			double x = a + k * h;
			double y = calcY(x, n);

			cout << "x = " << x << ";  y = " << y << endl;
			if (toFile)
			{
				fout << "x = " << x << ";  y = " << y << endl;
			}
		}

		if (toFile)
		{
			fout.close();
			cout << "\nThe results have been written to a file: " << endl;
			cout << filesystem::current_path().string() << "\\result.txt" << endl;
		}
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

	cout << endl;
	system("pause");
	return 0;
}
