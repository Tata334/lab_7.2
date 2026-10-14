#pragma once
#include "figure.h"

class Circle : public Figure
{
private:
    double* radius;    

public:
    Circle();
    Circle(double r);
    Circle(const Circle& other);
    Circle& operator=(const Circle& other);
    ~Circle() override;

    double CalcArea() override;     
    void Print() const override;

    double GetRadius() const;
    void SetRadius(double r);
};
