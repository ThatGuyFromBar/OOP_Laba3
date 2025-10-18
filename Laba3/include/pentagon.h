#pragma once
#include "Figure.h"

class Pentagon : public Figure {
public:
    // Конструкторы
    Pentagon();
    Pentagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4, const Point& p5);
    Pentagon(const Pentagon& other);
    Pentagon(Pentagon&& other) noexcept;
    
    // Деструктор
    ~Pentagon() override = default;
    
    // Операторы
    Pentagon& operator=(const Pentagon& other);
    Pentagon& operator=(Pentagon&& other) noexcept;
    bool operator==(const Figure& other) const override;
    
    // Клонирование
    Figure* clone() const override;
    
    // Геометрический центр
    Point geoCenter() const override;
    
    // Площадь
    double area() const override;

protected:
    size_t getPointsCount() const override { return 5; }
};