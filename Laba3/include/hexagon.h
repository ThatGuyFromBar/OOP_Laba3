#pragma once
#include "Figure.h"

class Hexagon : public Figure {
public:
    // Конструкторы
    Hexagon();
    Hexagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4, const Point& p5, const Point& p6);
    Hexagon(const Hexagon& other);
    Hexagon(Hexagon&& other) noexcept;
    
    // Деструктор
    ~Hexagon() override = default;
    
    // Операторы
    Hexagon& operator=(const Hexagon& other);
    Hexagon& operator=(Hexagon&& other) noexcept;
    bool operator==(const Figure& other) const override;
    
    // Клонирование
    Figure* clone() const override;
    
    // Геометрический центр
    Point geoCenter() const override;
    
    // Площадь
    double area() const override;

protected:
    size_t getPointsCount() const override { return 6; }
};