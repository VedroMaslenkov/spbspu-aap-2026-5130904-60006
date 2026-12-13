#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <memory>

#include "shape.hpp"

class Rectangle: public Shape {
public:
  Rectangle(point_t center, double width, double height);
  Rectangle(point_t bottomLeft, point_t topRight);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t newCenter) override;
  void move(double dx, double dy) override;
  void scale(double coefficient) override;
  point_t getCenter() const override;
  std::unique_ptr< Shape > clone() const override;

private:
  rectangle_t rect_;
};

#endif

