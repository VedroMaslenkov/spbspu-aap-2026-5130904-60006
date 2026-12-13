#include "poly-composite-shape.hpp"

#include <algorithm>
#include <stdexcept>

#include "scaling.hpp"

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

  const rectangle_t firstFrame = at(0).getFrameRect();
  double minX = firstFrame.pos.x - firstFrame.width / 2.0;
  double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
  double minY = firstFrame.pos.y - firstFrame.height / 2.0;
  double maxY = firstFrame.pos.y + firstFrame.height / 2.0;

  for (std::size_t i = 1; i < size(); ++i) {
    const rectangle_t frame = at(i).getFrameRect();
    minX = std::min(minX, frame.pos.x - frame.width / 2.0);
    maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
    minY = std::min(minY, frame.pos.y - frame.height / 2.0);
    maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
  }

  return rectangle_t{maxX - minX, maxY - minY, point_t{(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
}

point_t PolyCompositeShape::getCenter() const
{
  return getFrameRect().pos;
}

void PolyCompositeShape::move(point_t newCenter)
{
  const point_t c = getCenter();
  move(newCenter.x - c.x, newCenter.y - c.y);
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

