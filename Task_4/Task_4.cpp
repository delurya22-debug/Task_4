#include <conio.h>
#include "Canvas.h"

int main()
{
    Canvas canvas;

    // Добавляем примитивы в список
    canvas.AddPoint(50, 150, RGB(255, 0, 0));
    canvas.AddLine(10, 160, 200, 250, RGB(0, 255, 0));
    canvas.AddRectangle(50, 260, 200, 340, RGB(0, 0, 255), 0);
    canvas.AddEllipse(220, 160, 380, 290, RGB(255, 255, 0), 1);

    std::vector<Point> polyPoints;
    polyPoints.emplace_back(100, 250);
    polyPoints.emplace_back(150, 300);
    polyPoints.emplace_back(50, 300);
    canvas.AddPolygon(polyPoints, RGB(255, 0, 255), 1);         // розовый закрашенный треугольник

    // Вывод информации в консоль
    canvas.PrintInfo();

    // Рисование всех объектов на окне консоли
    canvas.Show();

    _getch(); // ждём нажатия клавиши, чтобы окно не закрылось
    return 0;
}