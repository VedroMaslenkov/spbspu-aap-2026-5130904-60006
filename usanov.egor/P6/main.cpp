#include <cmath>
#include <cstddef>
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

namespace {
constexpr double ZERO = 0.0;
constexpr double RECT_WIDTH = 4.0;
constexpr double RECT_HEIGHT = 2.0;
constexpr double RECT_LEFT = -5.0;
constexpr double RECT_BOTTOM = -5.0;
constexpr double RECT_RIGHT = -1.0;
constexpr double RECT_TOP = -3.0;
constexpr double QUAD_COORD = 4.0;
constexpr double POLYGON_CENTER = 10.0;
constexpr double POLYGON_RADIUS = 3.0;
constexpr int POLYGON_VERTICES = 6;
constexpr double GROUP_RECT_X = 20.0;
constexpr double GROUP_RECT_SIZE = 2.0;
constexpr double GROUP_REGULAR_X = 22.0;
constexpr int GROUP_REGULAR_VERTICES = 3;
constexpr double UNIT = 1.0;
constexpr double OUTER_LEFT = -10.0;
constexpr double OUTER_RIGHT = -6.0;
constexpr double OUTER_TOP = 4.0;
constexpr double EXTRA_X = 30.0;
constexpr double EXTRA_Y = 30.0;

void scaleAll(CompositeShape &figures, point_t center, double k) {
  for (std::size_t i = 0; i < figures.size(); ++i) {
    scaleAround(figures.at(i), center, k);
  }
}

void printFigures(const char *title, const CompositeShape &figures) {
  std::cout << title << std::endl;
  double total_area = 0.0;
  for (std::size_t i = 0; i < figures.size(); ++i) {
    const Shape &shape = figures.at(i);
    const rectangle_t frame = shape.getFrameRect();
    const double area = shape.getArea();
    total_area += area;
    std::cout << "figure " << i << "\n"
              << "  area: " << area << "\n"
              << "  frame: (" << frame.pos.x << ", " << frame.pos.y << ") "
              << frame.width << " x " << frame.height << "\n";
  }

  PolyCompositeShape whole;
  whole.append(figures);
  const rectangle_t frame = whole.getFrameRect();
  std::cout << "total area: " << total_area << "\n"
            << "total frame: (" << frame.pos.x << ", " << frame.pos.y << ") "
            << frame.width << " x " << frame.height << "\n\n";
}

} // namespace

int main() {
  std::cout << std::fixed << std::setprecision(3);

  try {
    CompositeShape figures;
    figures.append(std::make_shared<Rectangle>(point_t{ZERO, ZERO}, RECT_WIDTH,
                                               RECT_HEIGHT));
    figures.append(std::make_shared<Rectangle>(point_t{RECT_LEFT, RECT_BOTTOM},
                                               point_t{RECT_RIGHT, RECT_TOP}));
    figures.append(std::make_shared<Complexquad>(
        point_t{ZERO, ZERO}, point_t{QUAD_COORD, QUAD_COORD},
        point_t{QUAD_COORD, ZERO}, point_t{ZERO, QUAD_COORD}));
    figures.preappend(
        std::make_shared<Regular>(point_t{POLYGON_CENTER, POLYGON_CENTER},
                                  POLYGON_VERTICES, POLYGON_RADIUS));

    auto group = std::make_shared<PolyCompositeShape>();
    group->append(std::make_shared<Rectangle>(
        point_t{GROUP_RECT_X, ZERO}, GROUP_RECT_SIZE, GROUP_RECT_SIZE));
    group->append(std::make_shared<Regular>(point_t{GROUP_REGULAR_X, ZERO},
                                            GROUP_REGULAR_VERTICES, UNIT));
    figures.append(group);

    auto outer = std::make_shared<PolyCompositeShape>();
    outer->append(group);
    outer->append(std::make_shared<Complexquad>(
        point_t{OUTER_LEFT, ZERO}, point_t{OUTER_RIGHT, OUTER_TOP},
        point_t{OUTER_RIGHT, ZERO}, point_t{OUTER_LEFT, OUTER_TOP}));
    figures.append(outer);

    std::cout << "duplicates skipped by mergeAt: " << figures.mergeAt(0, outer)
              << "\n";

    const CompositeShape backup(figures);
    const CompositeShape &view = figures;
    const CompositeShape extended = view.append(
        std::make_shared<Rectangle>(point_t{EXTRA_X, EXTRA_Y}, UNIT, UNIT));
    std::cout << "figures: " << figures.size() << ", backup: " << backup.size()
              << ", extended: " << extended.size() << "\n\n";

    printFigures("Before", figures);

    std::cout << "Введите координаты точки масштабирования x y: ";
    double px = ZERO, py = ZERO;
    if (!(std::cin >> px >> py) || !std::isfinite(px) || !std::isfinite(py)) {
      std::cerr << "Ошибка: координаты точки должны быть "
                << "действительными числами\n";
      return 1;
    }

    std::cout << "Введите коэффициент масштабирования: ";
    double k = ZERO;
    if (!(std::cin >> k) || !std::isfinite(k) || k <= 0.0) {
      std::cerr << "Ошибка: коэффициент масштабирования должен быть "
                << "положительным числом\n";
      return 1;
    }

    scaleAll(figures, point_t{px, py}, k);

    printFigures("After", figures);
  } catch (const std::exception &e) {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
