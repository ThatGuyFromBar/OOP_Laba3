#include "../include/pentagon.h"
#include <cmath>

// Конструктор по умолчанию
Pentagon::Pentagon() : Figure() {
    points_count = 5;
    points = new Point[5];
}

// Конструктор с точками
Pentagon::Pentagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4, const Point& p5) {
    points_count = 5;
    points = new Point[5];
    points[0] = p1;
    points[1] = p2;
    points[2] = p3;
    points[3] = p4;
    points[4] = p5;
}

// Конструктор копирования
Pentagon::Pentagon(const Pentagon& other) : Figure(other) {}

// Конструктор перемещения
Pentagon::Pentagon(Pentagon&& other) noexcept : Figure(std::move(other)) {}

// Оператор присваивания (копирование)
Pentagon& Pentagon::operator=(const Pentagon& other) {
    if (this != &other) {
        Figure::operator=(other);
    }
    return *this;
}

// Оператор присваивания (перемещение)
Pentagon& Pentagon::operator=(Pentagon&& other) noexcept {
    if (this != &other) {
        Figure::operator=(std::move(other));
    }
    return *this;
}

// Оператор сравнения
bool Pentagon::operator==(const Figure& other) const {
    const Pentagon* otherPentagon = dynamic_cast<const Pentagon*>(&other);
    if (!otherPentagon) return false;
    
    for (unsigned int i = 0; i < points_count; ++i) {
        if (!(points[i] == otherPentagon->points[i])) {
            return false;
        }
    }
    return true;
}

// Клонирование
Figure* Pentagon::clone() const {
    return new Pentagon(*this);
}

// Геометрический центр
Point Pentagon::geoCenter() const {
    double centerX = 0.0, centerY = 0.0;
    for (unsigned int i = 0; i < points_count; ++i) {
        centerX += points[i].x;
        centerY += points[i].y;
    }
    return Point(centerX / points_count, centerY / points_count);
}

// Площадь пятиугольника
double Pentagon::area() const {
    // Разбиваем пятиугольник на треугольники от вершины 0
    double totalS = 0.0;
    
    for (unsigned int i = 1; i < points_count - 1; ++i) { // Считаем площадь всего пятиугольника как сумму площадей трёх его треугольников
        // Как если представить, что мы из одной вершины провели линии до двух противоположных => тогда мы как бы разделили пятиугольник на 3
        // треугольника
        double x1 = points[0].x, y1 = points[0].y;
        double x2 = points[i].x, y2 = points[i].y;
        double x3 = points[i + 1].x, y3 = points[i + 1].y;
        
        double triangleS = std::abs((x1*(y2 - y3) + x2*(y3 - y1) + x3*(y1 - y2)) / 2.0);
        totalS += triangleS;
    }
    
    return totalS;
}