#pragma once
#include <iostream>

class Point {
public:
    double x, y;

    Point();
    Point(double x, double y);
    
    bool operator==(const Point& other) const;
    
    friend std::ostream& operator<<(std::ostream& os, const Point& p); // Для вывода координат вершин
    friend std::istream& operator>>(std::istream& is, Point& p); // Для чтения фигур из ввода
};
