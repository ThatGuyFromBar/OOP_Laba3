#include "../include/hexagon.h"
#include <cmath>

// Конструктор по умолчанию
Hexagon::Hexagon() : Figure() {
    points_count = 6;
    points = new Point[6];
}

// Конструктор с точками
Hexagon::Hexagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4, const Point& p5, const Point& p6) {
    points_count = 6;
    points = new Point[6];
    points[0] = p1;
    points[1] = p2;
    points[2] = p3;
    points[3] = p4;
    points[4] = p5;
    points[5] = p6;
}

// Конструктор копирования
Hexagon::Hexagon(const Hexagon& other) : Figure(other) {}

// Конструктор перемещения
Hexagon::Hexagon(Hexagon&& other) noexcept : Figure(std::move(other)) {}

// Оператор присваивания (копирование)
Hexagon& Hexagon::operator=(const Hexagon& other) {
    if (this != &other) {
        Figure::operator=(other);
    }
    return *this;
}

// Оператор присваивания (перемещение)
Hexagon& Hexagon::operator=(Hexagon&& other) noexcept {
    if (this != &other) {
        Figure::operator=(std::move(other));
    }
    return *this;
}

// Оператор сравнения
bool Hexagon::operator==(const Figure& other) const {
    const Hexagon* otherHexagon = dynamic_cast<const Hexagon*>(&other);
    if (!otherHexagon) return false;
    
    for (unsigned int i = 0; i < points_count; ++i) {
        if (!(points[i] == otherHexagon->points[i])) {
            return false;
        }
    }
    return true;
}

// Клонирование
Figure* Hexagon::clone() const {
    return new Hexagon(*this);
}

// Геометрический центр
Point Hexagon::geoCenter() const {
    double centerX = 0.0, centerY = 0.0;
    for (unsigned int i = 0; i < points_count; ++i) {
        centerX += points[i].x;
        centerY += points[i].y;
    }
    return Point(centerX / points_count, centerY / points_count);
}

// Площадь шестиугольника
double Hexagon::area() const {
    // Разбиваем шестиугольник на треугольники от вершины 0
    double totalS = 0.0;
    
    for (unsigned int i = 1; i < points_count - 1; ++i) { // Считаем площадь всего шестиугольника как сумму площадей четырёх его треугольников
        // Как если представить, что мы из одной вершины провели линии до трёх противоположных => тогда мы как бы разделили шестиугольник на 4
        // треугольника
        double x1 = points[0].x, y1 = points[0].y;
        double x2 = points[i].x, y2 = points[i].y;
        double x3 = points[i + 1].x, y3 = points[i + 1].y;
        
        double triangleS = std::abs((x1*(y2 - y3) + x2*(y3 - y1) + x3*(y1 - y2)) / 2.0);
        totalS += triangleS;
    }
    
    return totalS;
}