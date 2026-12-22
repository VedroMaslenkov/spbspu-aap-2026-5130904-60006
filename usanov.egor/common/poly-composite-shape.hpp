#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include <memory>

#include "shape.hpp"
#include "composite-shape.hpp"

class PolyCompositeShape: public Shape, public CompositeShape {
public:
  PolyCompositeShape() = default;
  PolyCompositeShape(const PolyCompositeShape& other) = default;
  PolyCompositeShape(PolyCompositeShape&& other) noexcept = default;
  PolyCompositeShape& operator=(const PolyCompositeShape& other) = default;
  PolyCompositeShape& operator=(PolyCompositeShape&& other) noexcept = default;
  ~PolyCompositeShape() override = default;

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t new_center) override;
  void move(double dx, double dy) override;
  void scale(double coefficient) override;
  point_t getCenter() const override;
  std::unique_ptr< Shape > clone() const override;
};

#endif
