#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/complexquad.hpp"
#include "../common/regular.hpp"
#include "../common/scaling.hpp"
#include "../common/composite-shape.hpp"
#include "../common/poly-composite-shape.hpp"

namespace {

  void scaleAll(CompositeShape& figures, point_t center, double k)
  {
    for (std::size_t i = 0; i < figures.size(); ++i) {
      scaleAround(figures.at(i), center, k);
    }
  }

  void printFigures(const char* title, const CompositeShape& figures)
  {
    std::cout << "--- " << title << " ---\n";
    double totalArea = 0.0;
    for (std::size_t i = 0; i < figures.size(); ++i) {
      const Shape& shape = figures.at(i);
      const rectangle_t frame = shape.getFrameRect();
      const double area = shape.getArea();
      totalArea += area;
      std::cout << "figure " << i << "\n"
                << "  area: " << area << "\n"
                << "  frame: (" << frame.pos.x << ", " << frame.pos.y << ") " << frame.width << " x " << frame.height
                << "\n";
    }

    PolyCompositeShape whole;
    whole.append(figures);
    const rectangle_t frame = whole.getFrameRect();
    std::cout << "total area: " << totalArea << "\n"
              << "total frame: (" << frame.pos.x << ", " << frame.pos.y << ") " << frame.width << " x " << frame.height
              << "\n\n";
  }

}

int main()
{
  std::cout << std::fixed << std::setprecision(3);

  try {
    CompositeShape figures;
    figures.append(std::make_shared< Rectangle >(point_t{0.0, 0.0}, 4.0, 2.0));
    figures.append(std::make_shared< Rectangle >(point_t{-5.0, -5.0}, point_t{-1.0, -3.0}));
    figures.append(
        std::make_shared< Complexquad >(point_t{0.0, 0.0}, point_t{4.0, 4.0}, point_t{4.0, 0.0}, point_t{0.0, 4.0}));
    figures.preappend(std::make_shared< Regular >(point_t{10.0, 10.0}, 6, 3.0));

    auto group = std::make_shared< PolyCompositeShape >();
    group->append(std::make_shared< Rectangle >(point_t{20.0, 0.0}, 2.0, 2.0));
    group->append(std::make_shared< Regular >(point_t{22.0, 0.0}, 3, 1.0));
    figures.append(group);

    auto outer = std::make_shared< PolyCompositeShape >();
    outer->append(group);
    outer->append(std::make_shared< Complexquad >(
        point_t{-10.0, 0.0}, point_t{-6.0, 4.0}, point_t{-6.0, 0.0}, point_t{-10.0, 4.0}));
    figures.append(outer);

    std::cout << "duplicates skipped by mergeAt: " << figures.mergeAt(0, outer) << "\n";

    CompositeShape backup(figures);
    const CompositeShape& view = figures;
    CompositeShape extended = view.append(std::make_shared< Rectangle >(point_t{30.0, 30.0}, 1.0, 1.0));
    std::cout << "figures: " << figures.size() << ", backup: " << backup.size() << ", extended: " << extended.size()
              << "\n\n";

    printFigures("Before", figures);

    std::cout << "Введите координаты точки масштабирования x y: ";
    double px = 0.0, py = 0.0;
    if (!(std::cin >> px >> py) || !std::isfinite(px) || !std::isfinite(py)) {
      std::cerr << "Ошибка: координаты точки должны быть "
                << "действительными числами\n";
      return 1;
    }

    std::cout << "Введите коэффициент масштабирования: ";
    double k = 0.0;
    if (!(std::cin >> k) || !std::isfinite(k) || k <= 0.0) {
      std::cerr << "Ошибка: коэффициент масштабирования должен быть "
                << "положительным числом\n";
      return 1;
    }

    scaleAll(figures, point_t{px, py}, k);

    printFigures("After", figures);
  } catch (const std::exception& e) {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return 1;
  }

  return 0;
}

