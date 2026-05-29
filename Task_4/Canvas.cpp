#include "Canvas.h"

// Реализация классов примитивов
Point::Point() : x(0), y(0) {}

Point::Point(int x, int y) : x(x), y(y) {}

Line::Line(const Point& a, const Point& b) : p1(a), p2(b) {}

EllipseShape::EllipseShape(const Point& tl, const Point& br, bool isFilled)
    : topLeft(tl), bottomRight(br), filled(isFilled) {
}

RectShape::RectShape(const Point& tl, const Point& br, bool isFilled)
    : topLeft(tl), bottomRight(br), filled(isFilled) {
}

PolygonShape::PolygonShape(const std::vector<Point>& pts, bool isFilled)
    : points(pts), filled(isFilled) {
}

// Реализация методов Canvas
Canvas::Canvas() {
    // std::vector создаётся автоматически
}

Canvas::~Canvas() {
    Clear(); // освобождение памяти при уничтожении Canvas
}

void Canvas::AddPoint(int x, int y, COLORREF color) {
    Point* p = new Point(x, y);
    primitives.emplace_back(PRIM_POINT, p, color);
}

void Canvas::AddLine(int x1, int y1, int x2, int y2, COLORREF color) {
    Line* l = new Line(Point(x1, y1), Point(x2, y2));
    primitives.emplace_back(PRIM_LINE, l, color);
}

void Canvas::AddEllipse(int left, int top, int right, int bottom, COLORREF color, bool filled) {
    EllipseShape* e = new EllipseShape(Point(left, top), Point(right, bottom), filled);
    primitives.emplace_back(PRIM_ELLIPSE, e, color);
}

void Canvas::AddRectangle(int left, int top, int right, int bottom, COLORREF color, bool filled) {
    RectShape* r = new RectShape(Point(left, top), Point(right, bottom), filled);
    primitives.emplace_back(PRIM_RECTANGLE, r, color);
}

void Canvas::AddPolygon(const std::vector<Point>& points, COLORREF color, bool filled) {
    PolygonShape* poly = new PolygonShape(points, filled);
    primitives.emplace_back(PRIM_POLYGON, poly, color);
}

void Canvas::Remove(size_t index) {
    if (index >= primitives.size()) return;

    Primitive& prim = primitives[index];

    switch (prim.type) {
    case PRIM_POINT:
        delete static_cast<Point*>(prim.object);
        break;
    case PRIM_LINE:
        delete static_cast<Line*>(prim.object);
        break;
    case PRIM_ELLIPSE:
        delete static_cast<EllipseShape*>(prim.object);
        break;
    case PRIM_RECTANGLE:
        delete static_cast<RectShape*>(prim.object);
        break;
    case PRIM_POLYGON:
        delete static_cast<PolygonShape*>(prim.object);
        break;
    default:
        break;
    }

    primitives.erase(primitives.begin() + index);
}

void Canvas::Clear() {
    for (auto& prim : primitives) {
        switch (prim.type) {
        case PRIM_POINT:
            delete static_cast<Point*>(prim.object);
            break;
        case PRIM_LINE:
            delete static_cast<Line*>(prim.object);
            break;
        case PRIM_ELLIPSE:
            delete static_cast<EllipseShape*>(prim.object);
            break;
        case PRIM_RECTANGLE:
            delete static_cast<RectShape*>(prim.object);
            break;
        case PRIM_POLYGON:
            delete static_cast<PolygonShape*>(prim.object);
            break;
        default:
            break;
        }
    }
    primitives.clear();
}

void Canvas::PrintInfo() const {
    for (size_t i = 0; i < primitives.size(); ++i) {
        const Primitive& prim = primitives[i];
        std::cout << i << ": ";
        switch (prim.type) {
        case PRIM_POINT: {
            Point* p = static_cast<Point*>(prim.object);
            std::cout << "Point(" << p->x << ", " << p->y << ")";
            break;
        }
        case PRIM_LINE: {
            Line* l = static_cast<Line*>(prim.object);
            std::cout << "Line("
                << l->p1.x << ", " << l->p1.y << ") - ("
                << l->p2.x << ", " << l->p2.y << ")";
            break;
        }
        case PRIM_ELLIPSE: {
            EllipseShape* e = static_cast<EllipseShape*>(prim.object);
            std::cout << "Ellipse[" << e->topLeft.x << ", " << e->topLeft.y
                << "]-[" << e->bottomRight.x << ", " << e->bottomRight.y
                << "], filled=" << (e->filled ? "yes" : "no");
            break;
        }
        case PRIM_RECTANGLE: {
            RectShape* r = static_cast<RectShape*>(prim.object);
            std::cout << "Rectangle[" << r->topLeft.x << ", " << r->topLeft.y
                << "]-[" << r->bottomRight.x << ", " << r->bottomRight.y
                << "], filled=" << (r->filled ? "yes" : "no");
            break;
        }
        case PRIM_POLYGON: {
            PolygonShape* poly = static_cast<PolygonShape*>(prim.object);
            std::cout << "Polygon points=" << poly->points.size()
                << ", filled=" << (poly->filled ? "yes" : "no");
            break;
        }
        default:
            std::cout << "Unknown";
        }
        std::cout << std::endl;
    }
}

void Canvas::Show() const {
    HWND hWnd = GetConsoleWindow();
    HDC hdc = GetDC(hWnd);

    for (const Primitive& prim : primitives) {
        // Перо для контура
        HPEN pen = CreatePen(PS_SOLID, 1, prim.color);
        HGDIOBJ oldPen = SelectObject(hdc, pen);

        HBRUSH brush = nullptr;
        HBRUSH oldBrush = nullptr;

        switch (prim.type) {
        case PRIM_POINT: {
            Point* p = static_cast<Point*>(prim.object);
            // Рисуем маленький крестик вместо точки
            MoveToEx(hdc, p->x - 2, p->y, nullptr);
            LineTo(hdc, p->x + 2, p->y);
            MoveToEx(hdc, p->x, p->y - 2, nullptr);
            LineTo(hdc, p->x, p->y + 2);
            break;
        }
        case PRIM_LINE: {
            Line* l = static_cast<Line*>(prim.object);
            MoveToEx(hdc, l->p1.x, l->p1.y, nullptr);
            LineTo(hdc, l->p2.x, l->p2.y);
            break;
        }
        case PRIM_ELLIPSE: {
            EllipseShape* e = static_cast<EllipseShape*>(prim.object);
            if (e->filled) {
                brush = CreateSolidBrush(prim.color);
            }
            else {
                brush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
            }
            oldBrush = (HBRUSH)SelectObject(hdc, brush);
            Ellipse(hdc, e->topLeft.x, e->topLeft.y,
                e->bottomRight.x, e->bottomRight.y);
            break;
        }
        case PRIM_RECTANGLE: {
            RectShape* r = static_cast<RectShape*>(prim.object);
            if (r->filled) {
                brush = CreateSolidBrush(prim.color);
            }
            else {
                brush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
            }
            oldBrush = (HBRUSH)SelectObject(hdc, brush);
            Rectangle(hdc, r->topLeft.x, r->topLeft.y,
                r->bottomRight.x, r->bottomRight.y);
            break;
        }
        case PRIM_POLYGON: {
            PolygonShape* poly = static_cast<PolygonShape*>(prim.object);
            if (poly->filled) {
                brush = CreateSolidBrush(prim.color);
            }
            else {
                brush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
            }
            oldBrush = (HBRUSH)SelectObject(hdc, brush);

            if (!poly->points.empty()) {
                std::vector<POINT> gdiPoints(poly->points.size());
                for (size_t i = 0; i < poly->points.size(); ++i) {
                    gdiPoints[i].x = poly->points[i].x;
                    gdiPoints[i].y = poly->points[i].y;
                }
                Polygon(hdc, gdiPoints.data(), (int)gdiPoints.size());
            }
            break;
        }
        default:
            break;
        }

        if (brush) {
            SelectObject(hdc, oldBrush);
            DeleteObject(brush);
        }

        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }

    ReleaseDC(hWnd, hdc);
}