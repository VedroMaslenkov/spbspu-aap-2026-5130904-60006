#include "rectangle.hpp"

#include <stdexcept>

namespace usanov {
  namespace {
    constexpr double HALF = 2.0;
  }

  Rectangle::Rectangle(point_t center, double width, double height):
    rect_{width, height, center}
  {
    if (!(width > 0.0) || !(height > 0.0)) {
      throw std::invalid_argument("Rectangle: неверные размеры");
    }
  }

  Rectangle::Rectangle(point_t bottom_left, point_t top_right):
    rect_{}
  {
    rect_.width = top_right.x - bottom_left.x;
    rect_.height = top_right.y - bottom_left.y;
    rect_.pos.x = (bottom_left.x + top_right.x) / HALF;
    rect_.pos.y = (bottom_left.y + top_right.y) / HALF;
    if (!(rect_.width > 0.0) || !(rect_.height > 0.0)) {
      throw std::invalid_argument("Rectangle: неверные углы");
    }
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(point_t new_center)
  {
    rect_.pos = new_center;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double coefficient)
  {
    if (!(coefficient > 0.0)) {
      throw std::invalid_argument("Rectangle: коэффициент > 0");
    }
    rect_.width *= coefficient;
    rect_.height *= coefficient;
  }

  point_t Rectangle::getCenter() const
  {
    return rect_.pos;
  }

  std::unique_ptr< Shape > Rectangle::clone() const
  {
    return std::make_unique< Rectangle >(*this);
  }
}
