#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/complexquad.hpp"
#include "../common/regular.hpp"

namespace {

point_t centerOf(const Shape& shape)
{
    if (const auto* r = dynamic_cast<const Rectangle*>(&shape)) {
        return r->getCenter();
    }
    if (const auto* q = dynamic_cast<const Complexquad*>(&shape)) {
        return q->getCenter();
    }
    if (const auto* g = dynamic_cast<const Regular*>(&shape)) {
        return g->getCenter();
    }
    throw std::logic_error("centerOf: неизвестный тип фигуры");
}

void scaleAll(Shape* const shapes[], std::size_t count, point_t center,
              double k)
{
    for (std::size_t i = 0; i < count; ++i) {
        const point_t c = centerOf(*shapes[i]);
        shapes[i]->scale(k);
        const point_t target{center.x + k * (c.x - center.x),
                             center.y + k * (c.y - center.y)};
        shapes[i]->move(target);
    }
}

void printShapes(const char* title, const char* const names[],
                 Shape* const shapes[], std::size_t count)
{
    std::cout << "--- " << title << " ---\n";

    double totalArea = 0.0;
    double minX = 0.0, maxX = 0.0, minY = 0.0, maxY = 0.0;

    for (std::size_t i = 0; i < count; ++i) {
        const double area = shapes[i]->getArea();
        const rectangle_t frame = shapes[i]->getFrameRect();
        totalArea += area;

        const double left = frame.pos.x - frame.width / 2.0;
        const double right = frame.pos.x + frame.width / 2.0;
        const double bottom = frame.pos.y - frame.height / 2.0;
        const double top = frame.pos.y + frame.height / 2.0;
        if (i == 0) {
            minX = left;
            maxX = right;
            minY = bottom;
            maxY = top;
        } else {
            minX = std::min(minX, left);
            maxX = std::max(maxX, right);
            minY = std::min(minY, bottom);
            maxY = std::max(maxY, top);
        }

        std::cout << names[i] << "\n";
        std::cout << "  area: " << area << "\n";
        std::cout << "  frame: (" << frame.pos.x << ", " << frame.pos.y
                  << ") " << frame.width << " x " << frame.height << "\n";
    }

    std::cout << "total area: " << totalArea << "\n";
    std::cout << "total frame: (" << (minX + maxX) / 2.0 << ", "
              << (minY + maxY) / 2.0 << ") " << maxX - minX << " x "
              << maxY - minY << "\n\n";
}

}

int main()
{
    std::cout << std::fixed << std::setprecision(3);

    try {
        Rectangle rect1(point_t{0.0, 0.0}, 4.0, 2.0);
        Rectangle rect2(point_t{-5.0, -5.0}, point_t{-1.0, -3.0});
        Complexquad quad(point_t{0.0, 0.0}, point_t{4.0, 4.0},
                         point_t{4.0, 0.0}, point_t{0.0, 4.0});
        Regular polygon(point_t{10.0, 10.0}, 6, 3.0);

        Shape* shapes[] = {&rect1, &rect2, &quad, &polygon};
        const char* names[] = {"Rectangle 1", "Rectangle 2",
                               "Complexquad", "Regular"};
        const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

        printShapes("Before", names, shapes, count);

        std::cout << "Введите координаты точки масштабирования x y: ";
        double px = 0.0, py = 0.0;
        if (!(std::cin >> px >> py) || !std::isfinite(px)
            || !std::isfinite(py)) {
            std::cerr << "Ошибка: координаты точки должны быть "
                      << "действительными числами\n";
            return 1;
        }

        std::cout << "Введите коэффициент масштабирования: ";
        double k = 0.0;
        if (!(std::cin >> k) || !std::isfinite(k) || k <= 0.0) {
            std::cerr << "Ошибка: коэффициент масштабирования должен быть "
                      << "положительным числом\n";
            return 1;
        }

        scaleAll(shapes, count, point_t{px, py}, k);

        printShapes("After", names, shapes, count);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
