#include "../include/Figure.h"

// Конструктор для наследников
Figure::Figure() : points(nullptr), points_count(0) {}

// Конструктор копирования
Figure::Figure(const Figure& other) : points(nullptr), points_count(other.points_count) {
    copyPoints(other.points, other.points_count);
}

// Конструктор перемещения
Figure::Figure(Figure&& other) noexcept 
    : points(other.points), points_count(other.points_count) {
    other.points = nullptr;
    other.points_count = 0;
}

// Оператор присваивания (копирование)
Figure& Figure::operator=(const Figure& other) {
    if (this != &other) {
        clearPoints();
        points_count = other.points_count;
        copyPoints(other.points, other.points_count);
    }
    return *this;
}

// Оператор присваивания (перемещение)
Figure& Figure::operator=(Figure&& other) noexcept {
    if (this != &other) {
        clearPoints();
        points = other.points;
        points_count = other.points_count;
        other.points = nullptr;
        other.points_count = 0;
    }
    return *this;
}

// Оператор приведения к double (площадь фигуры)
Figure::operator double() const {
    return area();
}

// Оператор вывода
std::ostream& operator<<(std::ostream& os, const Figure& figure) {
    os << "Вершины: ";
    for (unsigned int i = 0; i < figure.points_count; ++i) {
        os << figure.points[i];
        if (i < figure.points_count - 1) {
            os << " ";
        }
    }
    return os;
}

// Оператор ввода
std::istream& operator>>(std::istream& is, Figure& figure) {
    figure.clearPoints();
    
    size_t vertexCount = figure.getPointsCount();
    figure.points_count = vertexCount;
    figure.points = new Point[vertexCount];
    
    for (size_t i = 0; i < vertexCount; ++i) {
        is >> figure.points[i];
    }
    return is;
}

// Копирование точек
void Figure::copyPoints(const Point* source, unsigned int count) {
    if (count > 0 && source != nullptr) {
        points = new Point[count];
        for (unsigned int i = 0; i < count; ++i) {
            points[i] = source[i];
        }
    }
}

// Очистка точек
void Figure::clearPoints() {
    delete[] points;
    points = nullptr;
    points_count = 0;
}