#pragma once
#include "figure.h"

class Rectangle : public Figure
{
private:
    double* width;
    double* height;

public:
    Rectangle();
    Rectangle(double w, double h);
    Rectangle(const Rectangle& other);
    Rectangle& operator=(const Rectangle& other);
    ~Rectangle() override;

    double CalcArea() override;
    void Print() const override;

    double GetWidth()  const;
    double GetHeight() const;
    void SetWidth(double w);
    void SetHeight(double h);
};
