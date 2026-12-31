#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include <memory>

#include "shape.hpp"

namespace usanov {
  class Complexquad: public Shape {
  public:
    Complexquad(point_t p1, point_t p2, point_t p3, point_t p4);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_center) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    point_t getCenter() const override;
    std::unique_ptr< Shape > clone() const override;

  private:
    static constexpr int VERTEX_COUNT = 4;
    point_t vertex(int i) const;
    point_t vertices_[VERTEX_COUNT];
    point_t center_;
    int shift_;
  };
}

#endif
