#pragma once
#include <string>
#include <istream>

// обчислення функції y для заданих x та n
double calcY(double x, int n);

// кількість значень x на проміжку [a; b] з кроком h
int countSteps(double a, double b, double h);

// рядок для виведення результату: "x = 1.000;  y = 2.083"
std::string formatLine(double x, double y);

// найменше та найбільше значення y на проміжку
double findMinY(double a, double b, double h, int n);
double findMaxY(double a, double b, double h, int n);

// перевірки (при помилці кидають виняток)
void checkValidInput(std::istream& in);   // std::runtime_error
void checkValidParams(int n);             // std::invalid_argument
void checkValidInterval(double a, double b);
void checkValidStep(double h);