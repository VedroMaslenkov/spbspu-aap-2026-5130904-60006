#include "regular.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace usanov {
  namespace {
    constexpr double PI = 3.14159265358979323846;
    constexpr double TWO_PI = 2.0 * PI;
    constexpr double HALF = 2.0;
    constexpr int MIN_VERTEX_COUNT = 3;
  }

  Regular::Regular(point_t center, int vertex_count, double radius):
    center_(center),
    vertex_count_(vertex_count),
    radius_(radius)
  {
    if (vertex_count < MIN_VERTEX_COUNT) {
      throw std::invalid_argument("Regular: углов меньше трёх");
    }
    if (!(radius > 0.0)) {
      throw std::invalid_argument("Regular: радиус должен быть > 0");
    }
  }

  point_t Regular::vertex(int i) const
  {
    const double angle = TWO_PI * i / vertex_count_;
    const double x = center_.x + radius_ * std::cos(angle);
    const double y = center_.y + radius_ * std::sin(angle);
    return {x, y};
  }

  double Regular::getArea() const
  {
    const double angle = TWO_PI / vertex_count_;
    return vertex_count_ * radius_ * radius_ * std::sin(angle) / HALF;
  }

  rectangle_t Regular::getFrameRect() const
  {
    const point_t first = vertex(0);
    double min_x = first.x, max_x = first.x;
    double min_y = first.y, max_y = first.y;
    for (int i = 1; i < vertex_count_; ++i) {
      const point_t v = vertex(i);
      min_x = std::min(min_x, v.x);
      max_x = std::max(max_x, v.x);
      min_y = std::min(min_y, v.y);
      max_y = std::max(max_y, v.y);
    }
    const point_t pos{(min_x + max_x) / HALF, (min_y + max_y) / HALF};
    return {max_x - min_x, max_y - min_y, pos};
  }

  void Regular::move(point_t new_center)
  {
    center_ = new_center;
  }

  void Regular::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Regular::scale(double coefficient)
  {
    if (!(coefficient > 0.0)) {
      throw std::invalid_argument("Regular: коэффициент > 0");
    }
    radius_ *= coefficient;
  }

  point_t Regular::getCenter() const
  {
    return center_;
  }

  std::unique_ptr< Shape > Regular::clone() const
  {
    return std::make_unique< Regular >(*this);
  }
}
