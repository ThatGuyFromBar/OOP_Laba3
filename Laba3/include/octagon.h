#pragma once
#include "Figure.h"

class Octagon : public Figure {
public:
    // Конструкторы
    Octagon();
    Octagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4, const Point& p5, const Point& p6, const Point& p7, const Point& p8);
    Octagon(const Octagon& other);
    Octagon(Octagon&& other) noexcept;
    
    // Деструктор
    ~Octagon() override = default;
    
    // Операторы
    Octagon& operator=(const Octagon& other);
    Octagon& operator=(Octagon&& other) noexcept;
    bool operator==(const Figure& other) const override;
    
    // Клонирование
    Figure* clone() const override;
    
    // Геометрический центр
    Point geoCenter() const override;
    
    // Площадь
    double area() const override;

protected:
    size_t getPointsCount() const override { return 8; }
};