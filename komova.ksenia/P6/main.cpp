#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/shapes/composite-shapes.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/xquare.hpp"
#include "../common/shapes/ring.hpp"

namespace komova {
  const int input_error_code = 1;

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), width = " << frame.width
              << ", height = " << frame.height;
  }

  void printShapes(const CompositeShape &shapes)
  {
    for (size_t i = 0; i < shapes.size(); i++) {
      const Shape &shape = shapes.get(i);
      std::cout << "shape " << i + 1 << ": area = " << shape.getArea() << "; frame: ";
      printFrame(shape.getFrameRect());
      std::cout << "\n";
    }
    std::cout << "total area = " << shapes.getArea() << "\n";
    std::cout << "total frame: ";
    printFrame(shapes.getFrameRect());
    std::cout << "\n";
  }

  void scaleShape(Shape &shape, point_t pt, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Invalid coefficient");
    }
    const point_t before = shape.getFrameRect().pos;
    shape.move(pt);
    const double dx = (pt.x - before.x) * k;
    const double dy = (pt.y - before.y) * k;
    shape.scale(k);
    shape.move(-dx, -dy);
  }
}

int main()
{
  const double rect1_xy = 0.0;
  const double rect1_width = 4.0;
  const double rect1_height = 2.0;

  const double rect2_x = -3.0;
  const double rect2_y = 1.0;
  const double rect2_side = 1.5;

  const double xquare_xy = 5.0;
  const double xquare_side = 3.0;

  const double ring_x = 1.0;
  const double ring_y = 7.0;
  const double ring_outer_radius = 2.5;
  const double ring_inner_radius = 2.0;

  komova::CompositeShape shapes;

  try {
    komova::Rectangle rect1(komova::point_t{rect1_xy, rect1_xy}, rect1_width, rect1_height);
    komova::Rectangle rect2(komova::point_t{rect2_x, rect2_y}, rect2_side, rect2_side);
    komova::Xquare xq(komova::point_t{xquare_xy, xquare_xy}, xquare_side);
    komova::Ring ring(komova::point_t{ring_x, ring_y}, ring_outer_radius, ring_inner_radius);
    shapes.append(rect1);
    shapes.preappend(rect2);
    shapes.add(1, xq);
    shapes.append(ring);
    std::cout << "Before scaling:\n";
    komova::printShapes(shapes);
    komova::point_t pt{};
    double k = 0.0;
    std::cout << "Enter point x y and scale factor k: ";
    if (!(std::cin >> pt.x >> pt.y >> k)) {
      std::cerr << "Error: invalid input\n";
      return komova::input_error_code;
    }
    komova::scaleShape(shapes, pt, k);
    std::cout << "After scaling:\n";
    komova::printShapes(shapes);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return komova::input_error_code;
  }
}

