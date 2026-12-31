#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include <memory>

#include "composite-shape.hpp"
#include "shape.hpp"

namespace usanov {
  class PolyCompositeShape: public Shape, public CompositeShape {
  public:
    PolyCompositeShape() = default;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_center) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    point_t getCenter() const override;
    std::unique_ptr< Shape > clone() const override;
  };
}

#endif
