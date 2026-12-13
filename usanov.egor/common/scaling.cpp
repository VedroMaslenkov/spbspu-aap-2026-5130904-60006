#include "scaling.hpp"

void scaleAround(Shape& shape, point_t center, double coefficient)
{
  const point_t oldCenter = shape.getCenter();
  shape.scale(coefficient);
  shape.move(
      point_t{center.x + coefficient * (oldCenter.x - center.x), center.y + coefficient * (oldCenter.y - center.y)});
}

