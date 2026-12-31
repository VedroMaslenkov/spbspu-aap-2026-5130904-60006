#include "complexquad.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace usanov {
  namespace {
    constexpr double EPSILON = 1e-12;
    constexpr double HALF = 2.0;

    point_t sub(point_t a, point_t b)
    {
      return {a.x - b.x, a.y - b.y};
    }

    double cross(point_t a, point_t b)
    {
      return a.x * b.y - a.y * b.x;
    }

    bool intersect(point_t a, point_t b, point_t c, point_t d, point_t & out)
    {
      const point_t ab = sub(b, a);
      const point_t cd = sub(d, c);
      const double denom = cross(ab, cd);
      if (std::fabs(denom) < EPSILON) {
        return false;
      }
      const point_t ac = sub(c, a);
      const double t = cross(ac, cd) / denom;
      const double u = cross(ac, ab) / denom;
      if (t < 0.0 || t > 1.0 || u < 0.0 || u > 1.0) {
        return false;
      }
      out = {a.x + t * ab.x, a.y + t * ab.y};
      return true;
    }
  }

  Complexquad::Complexquad(point_t p1, point_t p2, point_t p3, point_t p4):
    vertices_{p1, p2, p3, p4},
    center_{0.0, 0.0},
    shift_(0)
  {
    point_t o{0.0, 0.0};
    bool found = intersect(p1, p2, p3, p4, o);
    shift_ = 0;
    if (!found) {
      found = intersect(p2, p3, p4, p1, o);
      shift_ = 1;
    }
    if (!found) {
      throw std::invalid_argument("Complexquad: нет самопересечения");
    }
    center_ = o;
  }

  point_t Complexquad::vertex(int i) const
  {
    return vertices_[(i + shift_) % VERTEX_COUNT];
  }

  double Complexquad::getArea() const
  {
    const point_t o = center_;
    const point_t a1 = sub(vertex(1), o);
    const point_t a2 = sub(vertex(2), o);
    const point_t a3 = sub(vertex(3), o);
    const point_t a0 = sub(vertex(0), o);
    const double loop1 = std::fabs(cross(a1, a2));
    const double loop2 = std::fabs(cross(a3, a0));
    return (loop1 + loop2) / HALF;
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    double min_x = vertices_[0].x, max_x = vertices_[0].x;
    double min_y = vertices_[0].y, max_y = vertices_[0].y;
    for (int i = 1; i < VERTEX_COUNT; ++i) {
      min_x = std::min(min_x, vertices_[i].x);
      max_x = std::max(max_x, vertices_[i].x);
      min_y = std::min(min_y, vertices_[i].y);
      max_y = std::max(max_y, vertices_[i].y);
    }
    const point_t pos{(min_x + max_x) / HALF, (min_y + max_y) / HALF};
    return {max_x - min_x, max_y - min_y, pos};
  }

  void Complexquad::move(point_t new_center)
  {
    move(new_center.x - center_.x, new_center.y - center_.y);
  }

  void Complexquad::move(double dx, double dy)
  {
    for (point_t & v : vertices_) {
      v.x += dx;
      v.y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Complexquad::scale(double coefficient)
  {
    if (!(coefficient > 0.0)) {
      throw std::invalid_argument("Complexquad: коэффициент > 0");
    }
    for (point_t & v : vertices_) {
      v.x = center_.x + coefficient * (v.x - center_.x);
      v.y = center_.y + coefficient * (v.y - center_.y);
    }
  }

  point_t Complexquad::getCenter() const
  {
    return center_;
  }

  std::unique_ptr< Shape > Complexquad::clone() const
  {
    return std::make_unique< Complexquad >(*this);
  }
}
