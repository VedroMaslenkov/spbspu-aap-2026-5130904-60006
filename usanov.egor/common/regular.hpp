#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <memory>

#include "shape.hpp"

namespace usanov {
  class Regular: public Shape {
  public:
    Regular(point_t center, int vertex_count, double radius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_center) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    point_t getCenter() const override;
    std::unique_ptr< Shape > clone() const override;

  private:
    point_t vertex(int i) const;
    point_t center_;
    int vertex_count_;
    double radius_;
  };
}

#endif
