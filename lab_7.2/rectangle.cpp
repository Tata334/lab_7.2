#include "rectangle.h"
#include <iostream>
using namespace std;

Rectangle::Rectangle()
    : Figure("Прямоугольник"), width(new double(1.0)), height(new double(1.0))
{
    cout << "[DEBUG] Rectangle()\n";
}

Rectangle::Rectangle(double w, double h)
    : Figure("Прямоугольник"),
    width(new double(w > 0 ? w : 1.0)),
    height(new double(h > 0 ? h : 1.0))
{
    cout << "[DEBUG] Rectangle(double, double)\n";
}

Rectangle::Rectangle(const Rectangle& other)
    : Figure(other),
    width(new double(*other.width)),
    height(new double(*other.height))
{
    cout << "[DEBUG] Rectangle(const Rectangle&)\n";
}

Rectangle& Rectangle::operator=(const Rectangle& other)
{
    if (this != &other) {
        Figure::operator=(other);
        *width = *other.width;
        *height = *other.height;
    }
    return *this;
}

Rectangle::~Rectangle()
{
    cout << "[DEBUG] ~Rectangle()\n";
    delete width;
    delete height;
}

double Rectangle::CalcArea()
{
    cout << "[DEBUG] Rectangle::CalcArea()\n";
    return (*width) * (*height);
}

void Rectangle::Print() const
{
    cout << "[DEBUG] Rectangle::Print()\n";
    cout << "Фигура:     " << *name << "\n";
    cout << "Ширина:     " << *width << "\n";
    cout << "Высота:     " << *height << "\n";
    cout << "Площадь:    " << (*width) * (*height) << "\n";
}

double Rectangle::GetWidth()  const { return *width; }
double Rectangle::GetHeight() const { return *height; }

void Rectangle::SetWidth(double w) { if (w > 0) *width = w; }
void Rectangle::SetHeight(double h) { if (h > 0) *height = h; }