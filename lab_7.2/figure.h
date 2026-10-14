#pragma once

#include <string>

class Figure
{
protected:
    std::string* name;

public:
    Figure();
    Figure(const std::string& n);
    Figure(const Figure& other);
    Figure& operator=(const Figure& other);

    virtual ~Figure();              

    virtual double CalcArea() = 0;  
    virtual void Print() const;      

    std::string GetName() const;
    void SetName(const std::string& n);
};