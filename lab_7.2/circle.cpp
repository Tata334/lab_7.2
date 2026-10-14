#include "circle.h"
#include <iostream>
using namespace std;

Circle::Circle() : Figure("Круг"), radius(new double(1.0))
{
    cout << "[DEBUG] Circle()\n";
}

Circle::Circle(double r) : Figure("Круг"), radius(new double(r > 0 ? r : 1.0))
{
    cout << "[DEBUG] Circle(double)\n";
}

Circle::Circle(const Circle& other)
    : Figure(other), radius(new double(*other.radius))
{
    cout << "[DEBUG] Circle(const Circle&)\n";
}

Circle& Circle::operator=(const Circle& other)
{
    if (this != &other) {
        Figure::operator=(other);
        *radius = *other.radius;
    }
    return *this;
}

Circle::~Circle()
{
    cout << "[DEBUG] ~Circle()\n";
    delete radius;
}

double Circle::CalcArea()
{
    cout << "[DEBUG] Circle::CalcArea()\n";
    return 3.14159265358979 * (*radius) * (*radius);
}

void Circle::Print() const
{
    cout << "[DEBUG] Circle::Print()\n";
    cout << "Фигура:     " << *name << "\n";
    cout << "Радиус:     " << *radius << "\n";
    cout << "Площадь:    " << 3.14159265358979 * (*radius) * (*radius) << "\n";
}

double Circle::GetRadius() const { return *radius; }

void Circle::SetRadius(double r)
{
    if (r > 0) *radius = r;
    else cout << "[ОШИБКА] Радиус должен быть > 0.\n";
}