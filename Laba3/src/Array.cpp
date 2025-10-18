#include "../include/Array.h"
#include <stdexcept>

// Конструктор по умолчанию
Array::Array() : figures_count(0), max_num(10) {
    figures = new Figure*[max_num];
    for (unsigned int i = 0; i < max_num; ++i) {
        figures[i] = nullptr;
    }
}

// Конструктор с заданной емкостью
Array::Array(unsigned int capacity) : figures_count(0), max_num(capacity) {
    figures = new Figure*[max_num];
    for (unsigned int i = 0; i < max_num; ++i) {
        figures[i] = nullptr;
    }
}

// Конструктор копирования
Array::Array(const Array& other) : figures_count(other.figures_count), max_num(other.max_num) {
    figures = new Figure*[max_num];
    for (unsigned int i = 0; i < figures_count; ++i) {
        figures[i] = other.figures[i]->clone();
    }
    for (unsigned int i = figures_count; i < max_num; ++i) {
        figures[i] = nullptr;
    }
}

// Конструктор перемещения
Array::Array(Array&& other) noexcept 
    : figures_count(other.figures_count), max_num(other.max_num), figures(other.figures) {
    other.figures = nullptr;
    other.figures_count = 0;
    other.max_num = 0;
}

// Деструктор
Array::~Array() {
    for (unsigned int i = 0; i < figures_count; ++i) {
        delete figures[i];
    }
    delete[] figures;
}

// Оператор присваивания (копирование)
Array& Array::operator=(const Array& other) {
    if (this != &other) {
        // Очищаем текущие данные
        for (unsigned int i = 0; i < figures_count; ++i) {
            delete figures[i];
        }
        delete[] figures;
        // Копируем новые данные
        figures_count = other.figures_count;
        max_num = other.max_num;
        figures = new Figure*[max_num];
        for (unsigned int i = 0; i < figures_count; ++i) {
            figures[i] = other.figures[i]->clone();
        }
        for (unsigned int i = figures_count; i < max_num; ++i) {
            figures[i] = nullptr;
        }
    }
    return *this;
}

// Оператор присваивания (перемещение)
Array& Array::operator=(Array&& other) noexcept {
    if (this != &other) {
        // Очищаем текущие данные
        for (unsigned int i = 0; i < figures_count; ++i) {
            delete figures[i];
        }
        delete[] figures;
        // Перемещаем данные
        figures_count = other.figures_count;
        max_num = other.max_num;
        figures = other.figures;
        // Обнуляем other
        other.figures = nullptr;
        other.figures_count = 0;
        other.max_num = 0;
    }
    return *this;
}

// Оператор сравнения
bool Array::operator==(const Array& other) const {
    if (figures_count != other.figures_count) {
        return false;
    }
    for (unsigned int i = 0; i < figures_count; ++i) {
        if (!(*figures[i] == *other.figures[i])) {
            return false;
        }
    }
    return true;
}

// Оператор доступа по индексу
Figure* Array::operator[](unsigned int index) const {
    if (index >= figures_count) {
        throw std::out_of_range("Index out of range");
    }
    return figures[index];
}

// Увеличение размера массива
void Array::resize() {
    unsigned int new_max_num = max_num * 2;
    Figure** newFigures = new Figure*[new_max_num];
    // Копируем указатели
    for (unsigned int i = 0; i < figures_count; ++i) {
        newFigures[i] = figures[i];
    }
    for (unsigned int i = figures_count; i < new_max_num; ++i) {
        newFigures[i] = nullptr;
    }
    delete[] figures;
    figures = newFigures;
    max_num = new_max_num;
}

// Добавление фигуры в массив
void Array::addFigure(Figure* figure) {
    if (figures_count >= max_num) {
        resize();
    }
    figures[figures_count++] = figure;
}

// Удаление фигуры по индексу
void Array::removeFigure(unsigned int index) {
    if (index >= figures_count) {
        throw std::out_of_range("Index out of range");
    }
    delete figures[index];
    // Сдвигаем оставшиеся элементы
    for (unsigned int i = index; i < figures_count - 1; ++i) {
        figures[i] = figures[i + 1];
    }
    figures[--figures_count] = nullptr;
}

// Общая площадь всех фигур
double Array::totalArea() const {
    double total = 0.0;
    for (unsigned int i = 0; i < figures_count; ++i) {
        total += figures[i]->area();
    }
    return total;
}

// Вывод геометрических центров
void Array::printAllGeoCenters() const {
    std::cout << "Геометрические центры фигур:" << std::endl;
    for (unsigned int i = 0; i < figures_count; ++i) {
        std::cout << "Фигура " << i << ": " << figures[i]->geoCenter() << std::endl;
    }
}

// Вывод координат вершин
void Array::printAllPoints() const {
    std::cout << "Вершины фигур:" << std::endl;
    for (unsigned int i = 0; i < figures_count; ++i) {
        std::cout << "Фигура " << i << ": " << *figures[i] << std::endl;
    }
}

// Вывод площадей
void Array::printAllAreas() const {
    std::cout << "Площади фигур:" << std::endl;
    for (unsigned int i = 0; i < figures_count; ++i) {
        std::cout << "Фигура " << i << ": " << figures[i]->area() << std::endl;
    }
}