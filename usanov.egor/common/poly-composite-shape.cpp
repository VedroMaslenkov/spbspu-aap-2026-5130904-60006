#include "poly-composite-shape.hpp"

#include <algorithm>
#include <stdexcept>

#include "scaling.hpp"

namespace {
  constexpr double ZERO = 0.0;
  constexpr double HALF = 2.0;
}

double PolyCompositeShape::getArea() const
{
  double total = ZERO;
  for (std::size_t i = 0; i < size(); ++i) {
    total += at(i).getArea();
  }
  return total;
}

rectangle_t PolyCompositeShape::getFrameRect() const
{
  if (empty()) {
    return rectangle_t{ZERO, ZERO, point_t{ZERO, ZERO}};
  }

  const rectangle_t first_frame = at(0).getFrameRect();
  double min_x = first_frame.pos.x - first_frame.width / HALF;
  double max_x = first_frame.pos.x + first_frame.width / HALF;
  double min_y = first_frame.pos.y - first_frame.height / HALF;
  double max_y = first_frame.pos.y + first_frame.height / HALF;

  for (std::size_t i = 1; i < size(); ++i) {
    const rectangle_t current_frame = at(i).getFrameRect();
    min_x = std::min(min_x, current_frame.pos.x - current_frame.width / HALF);
    max_x = std::max(max_x, current_frame.pos.x + current_frame.width / HALF);
    min_y = std::min(min_y, current_frame.pos.y - current_frame.height / HALF);
    max_y = std::max(max_y, current_frame.pos.y + current_frame.height / HALF);
  }

  return rectangle_t{max_x - min_x, max_y - min_y, point_t{(min_x + max_x) / HALF, (min_y + max_y) / HALF}};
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
  if (!(coefficient > ZERO)) {
    throw std::invalid_argument("PolyCompositeShape::scale: коэффициент должен быть положительным");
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
