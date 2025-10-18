#include <gtest/gtest.h>
#include "point.h"
#include "Figure.h"
#include "Pentagon.h"
#include "Hexagon.h"
#include "Octagon.h"
#include "Array.h"
#include <sstream>
#include <memory>

// Тесты для Point
TEST(PointTest, DefaultConstructor) {
    Point p;
    EXPECT_DOUBLE_EQ(p.x, 0.0);
    EXPECT_DOUBLE_EQ(p.y, 0.0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point p(1.5, 2.5);
    EXPECT_DOUBLE_EQ(p.x, 1.5);
    EXPECT_DOUBLE_EQ(p.y, 2.5);
}

TEST(PointTest, EqualityOperator) {
    Point p1(1.0, 2.0);
    Point p2(1.0, 2.0);
    Point p3(3.0, 4.0);
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

// Тесты для Pentagon
TEST(PentagonTest, AreaCalculation) {
    // Правильный пятиугольник для простоты тестирования
    Pentagon pentagon(Point(0, 0), Point(1, 0), Point(1.309, 0.951), 
                     Point(0.5, 1.539), Point(-0.309, 0.951));
    double area = pentagon.area();
    EXPECT_GT(area, 0.0);
}

TEST(PentagonTest, GeoCenter) {
    Pentagon pentagon(Point(0, 0), Point(2, 0), Point(2, 2), Point(1, 3), Point(0, 2));
    Point center = pentagon.geoCenter();
    EXPECT_DOUBLE_EQ(center.x, 1.0);
    EXPECT_DOUBLE_EQ(center.y, 1.4);
}

// Тесты для Array - базовые операции
TEST(ArrayTest, DefaultConstructor) {
    Array array;
    EXPECT_EQ(array.getAmount(), 0);
    EXPECT_GE(array.getCapacity(), 0);
}

TEST(ArrayTest, AddFigures) {
    Array array;
    
    Pentagon* pentagon = new Pentagon(
        Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)
    );
    array.addFigure(pentagon);
    EXPECT_EQ(array.getAmount(), 1);
    
    Hexagon* hexagon = new Hexagon(
        Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(-0.5,0.5), Point(0,0.5)
    );
    array.addFigure(hexagon);
    EXPECT_EQ(array.getAmount(), 2);
}

TEST(ArrayTest, RemoveFigure) {
    Array array;
    
    array.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    array.addFigure(new Hexagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(-0.5,0.5), Point(0,0.5)));
    array.addFigure(new Octagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), 
                               Point(-0.5,0.5), Point(-0.5,-0.5), Point(0,-1), Point(1,-1)));
    
    EXPECT_EQ(array.getAmount(), 3);
    array.removeFigure(1);
    EXPECT_EQ(array.getAmount(), 2);
}

TEST(ArrayTest, RemoveFigureOutOfRange) {
    Array array;
    array.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    
    EXPECT_THROW(array.removeFigure(5), std::out_of_range);
    EXPECT_THROW(array.removeFigure(1), std::out_of_range);
}

TEST(ArrayTest, TotalAreaCalculation) {
    Array array;
    
    // Простые фигуры для предсказуемого расчета площади
    array.addFigure(new Pentagon(
        Point(0,0), Point(2,0), Point(2,2), Point(1,3), Point(0,2)
    ));
    
    array.addFigure(new Hexagon(
        Point(0,0), Point(2,0), Point(2,2), Point(1,3), Point(0,2), Point(-1,1)
    ));
    
    double totalArea = array.totalArea();
    EXPECT_GT(totalArea, 0.0);
    
    // Площадь должна быть суммой площадей всех фигур
    double pentagonArea = array[0]->area();
    double hexagonArea = array[1]->area();
    EXPECT_DOUBLE_EQ(totalArea, pentagonArea + hexagonArea);
}

TEST(ArrayTest, IndexOperator) {
    Array array;
    Pentagon* pentagon = new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5));
    array.addFigure(pentagon);
    
    Figure* retrieved = array[0];
    EXPECT_EQ(retrieved, pentagon);
    EXPECT_NE(dynamic_cast<Pentagon*>(retrieved), nullptr);
    
    EXPECT_THROW(array[1], std::out_of_range);
}

// Тесты для операторов копирования и перемещения Array
TEST(ArrayCopyMoveTest, CopyConstructor) {
    Array array1;
    array1.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    array1.addFigure(new Hexagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(-0.5,0.5), Point(0,0.5)));
    
    Array array2(array1); // Конструктор копирования
    
    EXPECT_EQ(array1.getAmount(), array2.getAmount());
    
    // Проверяем, что это глубокое копирование
    array1.removeFigure(0);
    EXPECT_EQ(array1.getAmount(), 1);
    EXPECT_EQ(array2.getAmount(), 2); // array2 не должен измениться
}

TEST(ArrayCopyMoveTest, MoveConstructor) {
    Array array1;
    array1.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    
    unsigned int originalAmount = array1.getAmount();
    Array array2(std::move(array1)); // Конструктор перемещения
    
    EXPECT_EQ(array2.getAmount(), originalAmount);
    EXPECT_EQ(array1.getAmount(), 0); // array1 должен быть пустым
}

TEST(ArrayCopyMoveTest, CopyAssignment) {
    Array array1, array2;
    array1.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    
    array2 = array1; // Оператор присваивания копированием
    
    EXPECT_EQ(array1.getAmount(), array2.getAmount());
}

TEST(ArrayCopyMoveTest, MoveAssignment) {
    Array array1, array2;
    array1.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    
    unsigned int originalAmount = array1.getAmount();
    array2 = std::move(array1); // Оператор присваивания перемещением
    
    EXPECT_EQ(array2.getAmount(), originalAmount);
    EXPECT_EQ(array1.getAmount(), 0);
}

// Тесты для вывода информации
TEST(ArrayOutputTest, PrintMethods) {
    Array array;
    array.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    
    // Тестируем, что методы не падают с исключениями
    EXPECT_NO_THROW(array.printAllGeoCenters());
    EXPECT_NO_THROW(array.printAllPoints());
    EXPECT_NO_THROW(array.printAllAreas());
    EXPECT_NO_THROW(array.totalArea());
}

// Тесты для сравнения фигур - исправленная версия
TEST(FigureComparisonTest, PentagonEquality) {
    Pentagon pentagon1(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5));
    Pentagon pentagon2(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5));
    Pentagon pentagon3(Point(0,0), Point(2,0), Point(2,2), Point(1,3), Point(0,2));
    
    // Используем указатели на базовый класс для избежания ambiguity
    const Figure& fig1 = pentagon1;
    const Figure& fig2 = pentagon2;
    const Figure& fig3 = pentagon3;
    
    EXPECT_TRUE(fig1 == fig2);
    EXPECT_FALSE(fig1 == fig3);
}

TEST(FigureComparisonTest, DifferentTypesNotEqual) {
    Pentagon pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5));
    Hexagon hexagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(-0.5,0.5), Point(0,0.5));
    
    // Используем указатели на базовый класс
    const Figure& fig1 = pentagon;
    const Figure& fig2 = hexagon;
    
    EXPECT_FALSE(fig1 == fig2);
}

// Тесты для оператора приведения к double
TEST(FigureConversionTest, DoubleConversion) {
    Pentagon pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5));
    double area = pentagon.area();
    double converted = static_cast<double>(pentagon);
    
    EXPECT_DOUBLE_EQ(area, converted);
}

// Тесты для геометрического центра
TEST(GeoCenterTest, PentagonCenter) {
    Pentagon pentagon(Point(0,0), Point(4,0), Point(4,4), Point(2,6), Point(0,4));
    Point center = pentagon.geoCenter();
    
    // Среднее арифметическое всех координат
    double expectedX = (0 + 4 + 4 + 2 + 0) / 5.0;
    double expectedY = (0 + 0 + 4 + 6 + 4) / 5.0;
    
    EXPECT_DOUBLE_EQ(center.x, expectedX);
    EXPECT_DOUBLE_EQ(center.y, expectedY);
}

// Тест на автоматическое увеличение размера массива
TEST(ArrayResizeTest, AutoResize) {
    Array array(2); // Маленькая начальная емкость
    
    array.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    array.addFigure(new Hexagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(-0.5,0.5), Point(0,0.5)));
    array.addFigure(new Octagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), 
                               Point(-0.5,0.5), Point(-0.5,-0.5), Point(0,-1), Point(1,-1)));
    
    // Должно произойти автоматическое увеличение размера
    EXPECT_EQ(array.getAmount(), 3);
    EXPECT_GE(array.getCapacity(), 3);
}

// Интеграционный тест - полный сценарий использования
TEST(IntegrationTest, CompleteWorkflow) {
    Array array;
    
    // Добавляем разные фигуры
    array.addFigure(new Pentagon(Point(0,0), Point(1,0), Point(1,1), Point(0,1), Point(0.5,1.5)));
    array.addFigure(new Hexagon(Point(0,0), Point(2,0), Point(2,2), Point(1,3), Point(0,2), Point(-1,1)));
    array.addFigure(new Octagon(Point(0,0), Point(3,0), Point(3,3), Point(2,4), 
                               Point(1,4), Point(0,3), Point(-1,2), Point(-1,1)));
    
    // Проверяем количество
    EXPECT_EQ(array.getAmount(), 3);
    
    // Проверяем общую площадь
    double totalArea = array.totalArea();
    EXPECT_GT(totalArea, 0.0);
    
    // Удаляем одну фигуру
    array.removeFigure(1);
    EXPECT_EQ(array.getAmount(), 2);
    
    // Проверяем, что оставшиеся фигуры корректны
    EXPECT_NE(dynamic_cast<Pentagon*>(array[0]), nullptr);
    EXPECT_NE(dynamic_cast<Octagon*>(array[1]), nullptr);
    
    // Проверяем, что общая площадь уменьшилась
    double newTotalArea = array.totalArea();
    EXPECT_LT(newTotalArea, totalArea);
}

// Тест для проверки работы с пустым массивом
TEST(EmptyArrayTest, OperationsOnEmptyArray) {
    Array array;
    
    EXPECT_EQ(array.getAmount(), 0);
    EXPECT_EQ(array.totalArea(), 0.0);
    EXPECT_NO_THROW(array.printAllGeoCenters()); // Не должно падать
    EXPECT_NO_THROW(array.printAllPoints());
    EXPECT_NO_THROW(array.printAllAreas());
    
    EXPECT_THROW(array[0], std::out_of_range);
    EXPECT_THROW(array.removeFigure(0), std::out_of_range);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}