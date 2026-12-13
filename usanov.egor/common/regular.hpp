#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <memory>

#include "shape.hpp"

class Regular: public Shape {
public:
  Regular(point_t center, int vertexCount, double radius);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t newCenter) override;
  void move(double dx, double dy) override;
  void scale(double coefficient) override;
  point_t getCenter() const override;
  std::unique_ptr< Shape > clone() const override;

private:
  point_t vertex(int i) const;

  point_t center_;
  int vertexCount_;
  double radius_;
};

#endif

