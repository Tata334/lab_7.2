#include "triangle.h"
#include <iostream>
#include <cmath>
using namespace std;

bool Triangle::IsValid(double a, double b, double c) const
{
    return a > 0 && b > 0 && c > 0 &&
        (a + b > c) && (a + c > b) && (b + c > a);
}

Triangle::Triangle()
    : Figure("Треугольник"),
    a(new double(3.0)), b(new double(4.0)), c(new double(5.0))
{
    cout << "[DEBUG] Triangle()\n";
}

Triangle::Triangle(double a_, double b_, double c_)
    : Figure("Треугольник"),
    a(new double(3.0)), b(new double(4.0)), c(new double(5.0))
{
    cout << "[DEBUG] Triangle(double,double,double)\n";
    if (IsValid(a_, b_, c_)) {
        *a = a_; *b = b_; *c = c_;
    }
    else {
        cout << "[ОШИБКА] Некорректные стороны. "
            "Установлены значения по умолчанию (3, 4, 5).\n";
    }
}

Triangle::Triangle(const Triangle& other)
    : Figure(other),
    a(new double(*other.a)),
    b(new double(*other.b)),
    c(new double(*other.c))
{
    cout << "[DEBUG] Triangle(const Triangle&)\n";
}

Triangle& Triangle::operator=(const Triangle& other)
{
    if (this != &other) {
        Figure::operator=(other);
        *a = *other.a;
        *b = *other.b;
        *c = *other.c;
    }
    return *this;
}

Triangle::~Triangle()
{
    cout << "[DEBUG] ~Triangle()\n";
    delete a;
    delete b;
    delete c;
}

double Triangle::CalcArea()
{
    cout << "[DEBUG] Triangle::CalcArea()\n";
    double p = (*a + *b + *c) / 2.0;        
    return sqrt(p * (p - *a) * (p - *b) * (p - *c));  
}

void Triangle::Print() const
{
    cout << "[DEBUG] Triangle::Print()\n";
    cout << "Фигура:     " << *name << "\n";
    cout << "Сторона a:  " << *a << "\n";
    cout << "Сторона b:  " << *b << "\n";
    cout << "Сторона c:  " << *c << "\n";
    double p = (*a + *b + *c) / 2.0;
    cout << "Площадь:    "
        << sqrt(p * (p - *a) * (p - *b) * (p - *c)) << "\n";
}

double Triangle::GetA() const { return *a; }
double Triangle::GetB() const { return *b; }
double Triangle::GetC() const { return *c; }

void Triangle::SetSides(double a_, double b_, double c_)
{
    if (IsValid(a_, b_, c_)) {
        *a = a_; *b = b_; *c = c_;
    }
    else {
        cout << "[ОШИБКА] Некорректные стороны, изменения не применены.\n";
    }
}