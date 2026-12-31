#include "scaling.hpp"

namespace usanov {
  void scaleAround(Shape & shape, point_t center, double coefficient)
  {
    const point_t old_center = shape.getCenter();
    shape.scale(coefficient);
    const double x = center.x + coefficient * (old_center.x - center.x);
    const double y = center.y + coefficient * (old_center.y - center.y);
    shape.move(point_t{x, y});
  }
}
