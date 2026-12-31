#include "poly-composite-shape.hpp"

#include <algorithm>
#include <stdexcept>

#include "scaling.hpp"

namespace usanov {
  namespace {
    constexpr double HALF = 2.0;
  }

  double PolyCompositeShape::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size(); ++i) {
      total += at(i).getArea();
    }
    return total;
  }

  rectangle_t PolyCompositeShape::getFrameRect() const
  {
    if (empty()) {
      return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
    }
    const rectangle_t first = at(0).getFrameRect();
    double min_x = first.pos.x - first.width / HALF;
    double max_x = first.pos.x + first.width / HALF;
    double min_y = first.pos.y - first.height / HALF;
    double max_y = first.pos.y + first.height / HALF;
    for (std::size_t i = 1; i < size(); ++i) {
      const rectangle_t frame = at(i).getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / HALF);
      max_x = std::max(max_x, frame.pos.x + frame.width / HALF);
      min_y = std::min(min_y, frame.pos.y - frame.height / HALF);
      max_y = std::max(max_y, frame.pos.y + frame.height / HALF);
    }
    const point_t pos{(min_x + max_x) / HALF, (min_y + max_y) / HALF};
    return rectangle_t{max_x - min_x, max_y - min_y, pos};
  }

  point_t PolyCompositeShape::getCenter() const
  {
    return getFrameRect().pos;
  }

  void PolyCompositeShape::move(point_t new_center)
  {
    const point_t c = getCenter();
    move(new_center.x - c.x, new_center.y - c.y);
  }

  void PolyCompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size(); ++i) {
      at(i).move(dx, dy);
    }
  }

  void PolyCompositeShape::scale(double coefficient)
  {
    if (!(coefficient > 0.0)) {
      throw std::invalid_argument("PolyCompositeShape: коэффициент > 0");
    }
    if (empty()) {
      return;
    }
    const point_t center = getCenter();
    for (std::size_t i = 0; i < size(); ++i) {
      scaleAround(at(i), center, coefficient);
    }
  }

  std::unique_ptr< Shape > PolyCompositeShape::clone() const
  {
    return std::make_unique< PolyCompositeShape >(*this);
  }
}
