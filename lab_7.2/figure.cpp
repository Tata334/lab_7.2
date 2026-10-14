#include "figure.h"
#include <iostream>
using namespace std;

Figure::Figure() : name(new string("Без имени"))
{
    cout << "[DEBUG] Figure()\n";
}

Figure::Figure(const string& n) : name(new string(n))
{
    cout << "[DEBUG] Figure(const string&)\n";
}

Figure::Figure(const Figure& other) : name(new string(*other.name))
{
    cout << "[DEBUG] Figure(const Figure&)\n";
}

Figure& Figure::operator=(const Figure& other)
{
    if (this != &other) *name = *other.name;
    return *this;
}

Figure::~Figure()
{
    cout << "[DEBUG] ~Figure() для \"" << *name << "\"\n";
    delete name;
}

void Figure::Print() const
{
    cout << "[DEBUG] Figure::Print()\n";
    cout << "Фигура: " << *name << "\n";
}

string Figure::GetName() const { return *name; }
void Figure::SetName(const string& n) { *name = n; }