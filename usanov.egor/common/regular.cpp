#include "regular.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {

const double PI = 3.14159265358979323846;

}

Regular::Regular(point_t center, int vertexCount, double radius)
    : center_(center), vertexCount_(vertexCount), radius_(radius)
{
    if (vertexCount < 3) {
        throw std::invalid_argument(
            "Regular: количество углов должно быть не меньше трёх");
    }
    if (!(radius > 0.0)) {
        throw std::invalid_argument(
            "Regular: радиус должен быть положительным");
    }
}

point_t Regular::vertex(int i) const
{
    const double angle = 2.0 * PI * i / vertexCount_;
    return {center_.x + radius_ * std::cos(angle),
            center_.y + radius_ * std::sin(angle)};
}

double Regular::getArea() const
{
    return vertexCount_ * radius_ * radius_
           * std::sin(2.0 * PI / vertexCount_) / 2.0;
}

rectangle_t Regular::getFrameRect() const
{
    point_t first = vertex(0);
    double minX = first.x, maxX = first.x;
    double minY = first.y, maxY = first.y;
    for (int i = 1; i < vertexCount_; ++i) {
        const point_t v = vertex(i);
        minX = std::min(minX, v.x);
        maxX = std::max(maxX, v.x);
        minY = std::min(minY, v.y);
        maxY = std::max(maxY, v.y);
    }
    return {maxX - minX, maxY - minY,
            {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
}

void Regular::move(point_t newCenter)
{
    center_ = newCenter;
}

void Regular::move(double dx, double dy)
{
    center_.x += dx;
    center_.y += dy;
}

void Regular::scale(double coefficient)
{
    if (!(coefficient > 0.0)) {
        throw std::invalid_argument(
            "Regular::scale: коэффициент должен быть положительным");
    }
    radius_ *= coefficient;
}

point_t Regular::getCenter() const
{
    return center_;
}
