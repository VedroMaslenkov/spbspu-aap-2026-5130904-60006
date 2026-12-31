#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <memory>

#include "shape.hpp"

namespace usanov {
  class Rectangle: public Shape {
  public:
    Rectangle(point_t center, double width, double height);
    Rectangle(point_t bottom_left, point_t top_right);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_center) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    point_t getCenter() const override;
    std::unique_ptr< Shape > clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
