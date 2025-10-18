#include "../include/octagon.h"
#include <cmath>

// Конструктор по умолчанию
Octagon::Octagon() : Figure() {
    points_count = 8;
    points = new Point[8];
}

// Конструктор с точками
Octagon::Octagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4, const Point& p5, const Point& p6, const Point& p7, const Point& p8) {
    points_count = 8;
    points = new Point[8];
    points[0] = p1;
    points[1] = p2;
    points[2] = p3;
    points[3] = p4;
    points[4] = p5;
    points[5] = p6;
    points[6] = p7;
    points[7] = p8;
}

// Конструктор копирования
Octagon::Octagon(const Octagon& other) : Figure(other) {}

// Конструктор перемещения
Octagon::Octagon(Octagon&& other) noexcept : Figure(std::move(other)) {}

// Оператор присваивания (копирование)
Octagon& Octagon::operator=(const Octagon& other) {
    if (this != &other) {
        Figure::operator=(other);
    }
    return *this;
}

// Оператор присваивания (перемещение)
Octagon& Octagon::operator=(Octagon&& other) noexcept {
    if (this != &other) {
        Figure::operator=(std::move(other));
    }
    return *this;
}

// Оператор сравнения
bool Octagon::operator==(const Figure& other) const {
    const Octagon* otherOctagon = dynamic_cast<const Octagon*>(&other);
    if (!otherOctagon) return false;
    
    for (unsigned int i = 0; i < points_count; ++i) {
        if (!(points[i] == otherOctagon->points[i])) {
            return false;
        }
    }
    return true;
}

// Клонирование
Figure* Octagon::clone() const {
    return new Octagon(*this);
}

// Геометрический центр
Point Octagon::geoCenter() const {
    double centerX = 0.0, centerY = 0.0;
    for (unsigned int i = 0; i < points_count; ++i) {
        centerX += points[i].x;
        centerY += points[i].y;
    }
    return Point(centerX / points_count, centerY / points_count);
}

// Площадь восьмиугольника
double Octagon::area() const {
    // Разбиваем восьмиугольник на треугольники от вершины 0
    double totalS = 0.0;
    
    for (unsigned int i = 1; i < points_count - 1; ++i) { // Считаем площадь всего восьмиугольника как сумму площадей шести его треугольников
        // Как если представить, что мы из одной вершины провели линии до пяти противоположных (не-соседних) => тогда мы как бы разделили восьмиугольник на 6
        // треугольников
        double x1 = points[0].x, y1 = points[0].y;
        double x2 = points[i].x, y2 = points[i].y;
        double x3 = points[i + 1].x, y3 = points[i + 1].y;
        
        double triangleS = std::abs((x1*(y2 - y3) + x2*(y3 - y1) + x3*(y1 - y2)) / 2.0);
        totalS += triangleS;
    }
    
    return totalS;
}