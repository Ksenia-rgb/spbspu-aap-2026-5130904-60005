#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "composite-shape.hpp"
#include "shape-utils.hpp"

int main()
{
  using namespace poddubnyj;

  const int error_code = 1;

  try {
    const double rect_w = 4.0;
    const double rect_h = 2.0;
    const point_t rect_pos = {1.0, 1.0};

    const double circle_r = 3.0;
    const point_t circle_pos = {-2.0, 4.0};

    const double inner_r = 1.0;
    const point_t inner_pos = {0.5, 0.5};
    const double outer_r = 4.0;
    const point_t outer_pos = {1.0, 1.0};

    Rectangle rect(rect_w, rect_h, rect_pos);
    Circle circle(circle_r, circle_pos);
    Rubber rubber(inner_r, inner_pos, outer_r, outer_pos);

    CompositeShape shapes;
    shapes.append(&rect);
    shapes.append(&circle);
    shapes.append(&rubber);

    std::cout << "Before scaling:\n";
    printShapesInfo(std::cout, shapes);

    point_t scale_center = {0.0, 0.0};
    double k = 0.0;
    if (!(std::cin >> scale_center.x >> scale_center.y >> k) || k <= 0.0) {
      std::cerr << "Error: invalid scaling parameters\n";
      return error_code;
    }

    scaleShapes(shapes, scale_center, k);

    std::cout << "\nAfter scaling:\n";
    printShapesInfo(std::cout, shapes);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return error_code;
  }

  return 0;
}
