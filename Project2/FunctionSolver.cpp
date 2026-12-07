#include "pch.h"
#include "FunctionSolver.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

// обчислення функції y для заданих x та n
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

// кількість значень x на проміжку (1e-9 компенсує похибку double)
int countSteps(double a, double b, double h)
{
    return (int)std::floor((b - a) / h + 1e-9) + 1;
}

// форматування рядка результату з трьома знаками після коми
std::string formatLine(double x, double y)
{
    std::ostringstream s;
    s << std::fixed << std::setprecision(3);
    s << "x = " << x << ";  y = " << y;
    return s.str();
}

double findMinY(double a, double b, double h, int n)
{
    int count = countSteps(a, b, h);
    double minY = calcY(a, n);
    for (int k = 1; k < count; k++)
    {
        double y = calcY(a + k * h, n);
        if (y < minY) minY = y;
    }
    return minY;
}

double findMaxY(double a, double b, double h, int n)
{
    int count = countSteps(a, b, h);
    double maxY = calcY(a, n);
    for (int k = 1; k < count; k++)
    {
        double y = calcY(a + k * h, n);
        if (y > maxY) maxY = y;
    }
    return maxY;
}

// чи користувач ввів число (а не букви)
void checkValidInput(std::istream& in)
{
    if (in.fail())
    {
        throw std::runtime_error("Incorrect input");
    }
}

// n має бути не менше 2
void checkValidParams(int n)
{
    if (n < 2)
    {
        throw std::invalid_argument("Input correct data: n must be >= 2");
    }
}

// b не може бути меншим за a
void checkValidInterval(double a, double b)
{
    if (b < a)
    {
        throw std::invalid_argument("Input correct data: b must be >= a");
    }
}

// крок h має бути більше нуля
void checkValidStep(double h)
{
    if (h <= 0)
    {
        throw std::invalid_argument("Input correct data: h must be > 0");
    }
}