#include "../include/Array.h"
#include "../include/pentagon.h"
#include "../include/hexagon.h"
#include "../include/octagon.h"
#include <iostream>
#include <memory>

void printMenu() {
    std::cout << "\nМеню:" << std::endl;
    std::cout << "1. Добавить пятиугольник" << std::endl;
    std::cout << "2. Добавить шестиугольник" << std::endl;
    std::cout << "3. Добавить восьмиугольник" << std::endl;
    std::cout << "4. Удалить фигуру по индексу" << std::endl;
    std::cout << "5. Вывести все геометрические центры" << std::endl;
    std::cout << "6. Вывести все вершины" << std::endl;
    std::cout << "7. Вывести все площади" << std::endl;
    std::cout << "8. Вывести общую площадь" << std::endl;
    std::cout << "9. Вывести информацию о всех фигурах" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Выберите опцию: ";
}

void addPentagon(Array& array) {
    std::cout << "Введите 10 координат (x y) для 5 вершин пятиугольника:" << std::endl;
    Point points[5];
    for (int i = 0; i < 5; ++i) {
        std::cin >> points[i];
    }
    array.addFigure(new Pentagon(points[0], points[1], points[2], points[3], points[4]));
    std::cout << "Пятиугольник добавлен" << std::endl;
}

void addHexagon(Array& array) {
    std::cout << "Введите 12 координат (x y) для 6 вершин шестиугольника:" << std::endl;
    Point points[6];
    for (int i = 0; i < 6; ++i) {
        std::cin >> points[i];
    }
    array.addFigure(new Hexagon(points[0], points[1], points[2], points[3], points[4], points[5]));
    std::cout << "Шестиугольник добавлен" << std::endl;
}

void addOctagon(Array& array) {
    std::cout << "Введите 16 координат (x y) для 8 вершин восьмиугольника:" << std::endl;
    Point points[8];
    for (int i = 0; i < 8; ++i) {
        std::cin >> points[i];
    }
    array.addFigure(new Octagon(points[0], points[1], points[2], points[3], points[4], points[5], points[6], points[7]));
    std::cout << "Восьмиугольник добавлен" << std::endl;
}

void removeFigure(Array& array) {
    unsigned int index;
    std::cout << "Введите индекс фигуры для удаления: ";
    std::cin >> index;
    try {
        array.removeFigure(index);
        std::cout << "Фигура удалена" << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "Ошибка: неверный индекс" << std::endl;
    }
}

int main() {
    Array array;
    int choice;

    do {
        printMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                addPentagon(array);
                break;
            case 2:
                addHexagon(array);
                break;
            case 3:
                addOctagon(array);
                break;
            case 4:
                removeFigure(array);
                break;
            case 5:
                array.printAllGeoCenters();
                break;
            case 6:
                array.printAllPoints();
                break;
            case 7:
                array.printAllAreas();
                break;
            case 8:
                std::cout << "Общая площадь всех фигур: " << array.totalArea() << std::endl;
                break;
            case 9:
                array.printAllGeoCenters();
                array.printAllPoints();
                array.printAllAreas();
                std::cout << "Общая площадь: " << array.totalArea() << std::endl;
                break;
            case 0:
                std::cout << "Выход..." << std::endl;
                break;
            default:
                std::cout << "Нет такой опции" << std::endl;
        }
    } while (choice = 0);

    return 0;
}