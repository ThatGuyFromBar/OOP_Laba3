#pragma once
#include "Figure.h"
#include <iostream>

class Array {
private:
    unsigned int figures_count;
    unsigned int max_num;
    Figure** figures;

    void resize();

public:
    // Конструкторы
    Array();
    explicit Array(unsigned int capacity);
    Array(const Array& other);
    Array(Array&& other) noexcept;

    // Деструктор
    ~Array();

    // Операторы
    Array& operator=(const Array& other);
    Array& operator=(Array&& other) noexcept;
    bool operator==(const Array& other) const;
    Figure* operator[](unsigned int index) const;

    // Основные методы
    void addFigure(Figure* figure);
    void removeFigure(unsigned int index);
    double totalArea() const;
    void printAllGeoCenters() const;
    void printAllPoints() const;
    void printAllAreas() const;

    // Вспомогательное
    unsigned int getAmount() const { return figures_count; }
    unsigned int getCapacity() const { return max_num; }
};