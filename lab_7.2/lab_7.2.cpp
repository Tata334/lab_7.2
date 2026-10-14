#include <iostream>
#include <clocale>
#include "figure.h"
#include "circle.h"
#include "rectangle.h"
#include "triangle.h"       
using namespace std;

void PrintInfo(Figure* f)
{
    cout << "--------------------------------\n";
    f->Print();                                    
    cout << "CalcArea() = " << f->CalcArea() << "\n"; 
    cout << "--------------------------------\n";
}

int main()
{
    setlocale(LC_ALL, "ru");

    cout << "=== Выберите фигуру ===\n";
    cout << "1 - Круг\n";
    cout << "2 - Прямоугольник\n";
    cout << "3 - Треугольник\n";                    
    cout << "Ваш выбор: ";

    int choice;
    cin >> choice;

    Figure* fig = nullptr;                          

    if (choice == 1) {
        double r;
        cout << "Введите радиус: ";
        cin >> r;
        fig = new Circle(r);
    }
    else if (choice == 2) {
        double w, h;
        cout << "Введите ширину: ";
        cin >> w;
        cout << "Введите высоту: ";
        cin >> h;
        fig = new Rectangle(w, h);
    }
    else if (choice == 3) {                       
        double a, b, c;
        cout << "Введите сторону a: ";
        cin >> a;
        cout << "Введите сторону b: ";
        cin >> b;
        cout << "Введите сторону c: ";
        cin >> c;
        fig = new Triangle(a, b, c);                
    }
    else {
        cout << "Неверный выбор.\n";
        return 0;
    }

    cout << "\n=== Информация о созданном объекте ===\n";
    PrintInfo(fig);

    delete fig;                                      

    return 0;
}