#include "complexquad.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
  constexpr double EPSILON = 1e-12;
  constexpr double HALF = 2.0;
  constexpr double ZERO = 0.0;
  constexpr double ONE = 1.0;

  point_t sub(point_t a, point_t b)
  {
    return {a.x - b.x, a.y - b.y};
  }

  double cross(point_t a, point_t b)
  {
    return a.x * b.y - a.y * b.x;
  }

  bool segmentIntersection(point_t a, point_t b, point_t c, point_t d, point_t& out)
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
    if (t < ZERO || t > ONE || u < ZERO || u > ONE) {
      return false;
    }
    out = {a.x + t * ab.x, a.y + t * ab.y};
    return true;
  }

}

Complexquad::Complexquad(point_t p1, point_t p2, point_t p3, point_t p4):
  vertices_{p1, p2, p3, p4},
  center_{ZERO, ZERO},
  shift_(0)
{
  point_t o{ZERO, ZERO};
  if (segmentIntersection(vertices_[0], vertices_[1], vertices_[2], vertices_[3], o)) {
    shift_ = 0;
  } else if (segmentIntersection(vertices_[1], vertices_[2], vertices_[3], vertices_[0], o)) {
    shift_ = 1;
  } else {
    throw std::invalid_argument("Complexquad: вершины должны задавать четырёхугольник "
                                "с самопересечением");
  }
  center_ = o;
}

point_t Complexquad::vertex(int i) const
{
  return vertices_[(i + shift_) % 4];
}

double Complexquad::getArea() const
{
  const double loop1 = std::fabs(cross(sub(vertex(1), center_), sub(vertex(2), center_)));
  const double loop2 = std::fabs(cross(sub(vertex(3), center_), sub(vertex(0), center_)));
  return (loop1 + loop2) / HALF;
}

rectangle_t Complexquad::getFrameRect() const
{
  double min_x = vertices_[0].x, max_x = min_x;
  double min_y = vertices_[0].y, max_y = min_y;
  for (int i = 1; i < 4; ++i) {
    min_x = std::min(min_x, vertices_[i].x);
    max_x = std::max(max_x, vertices_[i].x);
    min_y = std::min(min_y, vertices_[i].y);
    max_y = std::max(max_y, vertices_[i].y);
  }
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / HALF, (min_y + max_y) / HALF}};
}

void Complexquad::move(point_t new_center)
{
  move(new_center.x - center_.x, new_center.y - center_.y);
}

void Complexquad::move(double dx, double dy)
{
  for (point_t& v : vertices_) {
    v.x += dx;
    v.y += dy;
  }
  center_.x += dx;
  center_.y += dy;
}

void Complexquad::scale(double coefficient)
{
  if (!(coefficient > ZERO)) {
    throw std::invalid_argument("Complexquad::scale: коэффициент должен быть положительным");
  }
  for (point_t& v : vertices_) {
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
