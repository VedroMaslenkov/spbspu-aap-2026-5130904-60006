#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/complexquad.hpp"
#include "../common/composite-shape.hpp"
#include "../common/poly-composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/scaling.hpp"
#include "../common/shape.hpp"

using usanov::Complexquad;
using usanov::CompositeShape;
using usanov::point_t;
using usanov::PolyCompositeShape;
using usanov::Rectangle;
using usanov::rectangle_t;
using usanov::Regular;
using usanov::scaleAround;
using usanov::Shape;

namespace {
  constexpr double ZERO = 0.0;
  constexpr double HALF = 2.0;
  constexpr double RECT_W = 4.0;
  constexpr double RECT_H = 2.0;
  constexpr double RECT2_LEFT = -5.0;
  constexpr double RECT2_BOTTOM = -5.0;
  constexpr double RECT2_RIGHT = -1.0;
  constexpr double RECT2_TOP = -3.0;
  constexpr double QUAD_SIZE = 4.0;
  constexpr double REG_CENTER = 10.0;
  constexpr double REG_RADIUS = 3.0;
  constexpr int REG_VERTICES = 6;
  constexpr double GROUP_X = 20.0;
  constexpr double G_SIZE = 2.0;
  constexpr double GROUP_REG_X = 22.0;
  constexpr int G_REG_V = 3;
  constexpr double G_REG_R = 1.0;
  constexpr double OUTER_LEFT = -10.0;
  constexpr double OUTER_RIGHT = -6.0;
  constexpr double OUTER_TOP = 4.0;
  constexpr double EXTRA_POS = 30.0;
  constexpr double EXTRA_SIZE = 1.0;
  constexpr int PRECISION = 3;

  void scaleAll(CompositeShape & figures, point_t center, double k)
  {
    for (std::size_t i = 0; i < figures.size(); ++i) {
      scaleAround(figures.at(i), center, k);
    }
  }

  void printFigures(const char * title, const CompositeShape & figures)
  {
    std::cout << "--- " << title << " ---\n";
    double total_area = 0.0;
    for (std::size_t i = 0; i < figures.size(); ++i) {
      const Shape & shape = figures.at(i);
      const rectangle_t frame = shape.getFrameRect();
      const double area = shape.getArea();
      total_area += area;
      std::cout << "figure " << i << "\n"
                << "  area: " << area << "\n"
                << "  frame: (" << frame.pos.x << ", " << frame.pos.y << ") " << frame.width << " x " << frame.height
                << "\n";
    }
    PolyCompositeShape whole;
    whole.append(figures);
    const rectangle_t frame = whole.getFrameRect();
    std::cout << "total area: " << total_area << "\n"
              << "total frame: (" << frame.pos.x << ", " << frame.pos.y << ") " << frame.width << " x " << frame.height
              << "\n\n";
  }
}

int main()
{
  std::cout << std::fixed << std::setprecision(PRECISION);
  try {
    const point_t zero{ZERO, ZERO};
    const point_t rect2_a{RECT2_LEFT, RECT2_BOTTOM};
    const point_t rect2_b{RECT2_RIGHT, RECT2_TOP};
    const point_t quad_b{QUAD_SIZE, QUAD_SIZE};
    const point_t quad_c{QUAD_SIZE, ZERO};
    const point_t quad_d{ZERO, QUAD_SIZE};
    const point_t reg_c{REG_CENTER, REG_CENTER};
    const point_t group_rect_c{GROUP_X, ZERO};
    const point_t group_reg_c{GROUP_REG_X, ZERO};
    const point_t outer_a{OUTER_LEFT, ZERO};
    const point_t outer_b{OUTER_RIGHT, OUTER_TOP};
    const point_t outer_c{OUTER_RIGHT, ZERO};
    const point_t outer_d{OUTER_LEFT, OUTER_TOP};
    const point_t extra_c{EXTRA_POS, EXTRA_POS};

    CompositeShape figures;
    figures.append(std::make_shared< Rectangle >(zero, RECT_W, RECT_H));
    figures.append(std::make_shared< Rectangle >(rect2_a, rect2_b));
    auto quad = std::make_shared< Complexquad >(zero, quad_b, quad_c, quad_d);
    figures.append(quad);
    auto reg = std::make_shared< Regular >(reg_c, REG_VERTICES, REG_RADIUS);
    figures.preappend(reg);

    auto group = std::make_shared< PolyCompositeShape >();
    auto grect = std::make_shared< Rectangle >(group_rect_c, G_SIZE, G_SIZE);
    auto greg = std::make_shared< Regular >(group_reg_c, G_REG_V, G_REG_R);
    group->append(grect);
    group->append(greg);
    figures.append(group);

    auto outer = std::make_shared< PolyCompositeShape >();
    outer->append(group);
    auto oq = std::make_shared< Complexquad >(outer_a, outer_b, outer_c, outer_d);
    outer->append(oq);
    figures.append(outer);

    const std::size_t skipped = figures.mergeAt(0, outer);
    std::cout << "duplicates skipped by mergeAt: " << skipped << "\n";

    const CompositeShape backup(figures);
    const CompositeShape & view = figures;
    auto extra = std::make_shared< Rectangle >(extra_c, EXTRA_SIZE, EXTRA_SIZE);
    const CompositeShape extended = view.append(extra);
    std::cout << "figures: " << figures.size() << ", backup: " << backup.size() << ", extended: " << extended.size()
              << "\n\n";

    printFigures("Before", figures);

    std::cout << "Введите координаты точки масштабирования x y: ";
    double px = ZERO, py = ZERO;
    if (!(std::cin >> px >> py) || !std::isfinite(px) || !std::isfinite(py)) {
      std::cerr << "Ошибка: координаты точки должны быть "
                << "действительными числами\n";
      return EXIT_FAILURE;
    }

    std::cout << "Введите коэффициент масштабирования: ";
    double k = ZERO;
    if (!(std::cin >> k) || !std::isfinite(k) || k <= ZERO) {
      std::cerr << "Ошибка: коэффициент масштабирования должен быть "
                << "положительным числом\n";
      return EXIT_FAILURE;
    }

    scaleAll(figures, point_t{px, py}, k);
    printFigures("After", figures);
  } catch (const std::exception & e) {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return EXIT_FAILURE;
  }
  return 0;
}
