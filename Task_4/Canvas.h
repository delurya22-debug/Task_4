#pragma once

#include <windows.h>
#include <vector>
#include <iostream>

// Типы примитивов
enum PrimitiveType {
    PRIM_POINT = 1,
    PRIM_LINE,
    PRIM_ELLIPSE,
    PRIM_RECTANGLE,
    PRIM_POLYGON
};

// Класс точки
class Point {
public:
    int x;
    int y;

    Point();
    Point(int x, int y);
};

// Отрезок
class Line {
public:
    Point p1;
    Point p2;

    Line(const Point& a, const Point& b);
};

// Эллипс (по двум углам прямоугольника)
class EllipseShape {
public:
    Point topLeft;
    Point bottomRight;
    bool filled;

    EllipseShape(const Point& tl, const Point& br, bool isFilled);
};

// Прямоугольник (по двум углам)
class RectShape {
public:
    Point topLeft;
    Point bottomRight;
    bool filled;

    RectShape(const Point& tl, const Point& br, bool isFilled);
};

// Многоугольник
class PolygonShape {
public:
    std::vector<Point> points;
    bool filled;

    PolygonShape(const std::vector<Point>& pts, bool isFilled);
};

// Элемент списка примитивов
struct Primitive {
    PrimitiveType type;
    void* object;   // указатель на конкретный примитив (Point, Line, EllipseShape, RectShape, PolygonShape)
    COLORREF color; // цвет примитива

    Primitive(PrimitiveType t, void* obj, COLORREF col)
        : type(t), object(obj), color(col) {
    }
};

// Класс Canvas
class Canvas {
private:
    std::vector<Primitive> primitives; // список примитивов

public:
    Canvas();
    ~Canvas();

    // Методы добавления объектов
    void AddPoint(int x, int y, COLORREF color);
    void AddLine(int x1, int y1, int x2, int y2, COLORREF color);
    void AddEllipse(int left, int top, int right, int bottom, COLORREF color, bool filled);
    void AddRectangle(int left, int top, int right, int bottom, COLORREF color, bool filled);
    void AddPolygon(const std::vector<Point>& points, COLORREF color, bool filled);

    // Удаление по индексу
    void Remove(size_t index);

    // Полная очистка списка
    void Clear();

    // Вывод информации в консоль
    void PrintInfo() const;

    // Рисование всех примитивов
    void Show() const;
};