#pragma once
#include "figure.h"

class Triangle : public Figure
{
private:
    double* a;   
    double* b;   
    double* c;   

    bool IsValid(double a, double b, double c) const;

public:
    Triangle();
    Triangle(double a, double b, double c);
    Triangle(const Triangle& other);
    Triangle& operator=(const Triangle& other);
    ~Triangle() override;

    double CalcArea() override;       
    void Print() const override;      

    double GetA() const;
    double GetB() const;
    double GetC() const;

    void SetSides(double a, double b, double c);
};