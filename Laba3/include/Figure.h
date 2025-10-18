#pragma once
#include "point.h"
#include <iostream>

class Figure {
protected:
    Point* points;              
    unsigned int points_count;

    Figure(); // конструктор для наследников

    // Для управления списком вершин
    virtual size_t getPointsCount() const = 0;
    void copyPoints(const Point* source, unsigned int count);
    void clearPoints();
public:
    // Конструкторы + деструктор
    Figure(const Figure& other);
    Figure(Figure&& other) noexcept;
    virtual ~Figure() = default;

    // Для операций копирования (=), перемещения (=) и сравнения (==)
    virtual bool operator==(const Figure& other) const = 0;
    Figure& operator=(const Figure& other);
    Figure& operator=(Figure&& other) noexcept;
    virtual Figure* clone() const = 0;

    // Геометрический центр
    virtual Point geoCenter() const = 0;

    // Площадь
    virtual double area() const = 0;
    virtual operator double() const;

    // Перегрузка операторов ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const Figure& figure);
    friend std::istream& operator>>(std::istream& is, Figure& figure);
};