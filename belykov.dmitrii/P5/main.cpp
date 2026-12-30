#include "../common/shape-demo.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/circle.hpp"
#include "../common/shapes/polygon.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/base-types.hpp"

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>

namespace belykov
{
  namespace
  {
    const double k_rect_w = 10.0;
    const double k_rect_h = 5.0;
    const double k_rect_cx = 2.0;
    const double k_rect_cy = 3.0;
    const double k_rect_lb = -5.0;
    const double k_rect_rt = 5.0;
    const double k_circle_x = 1.2;
    const double k_circle_y = -2.14;
    const double k_circle_r = 5.0;
    const std::size_t k_poly_count = 4;

    void createShapes(Shape** shapes)
    {
      const point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 3.0}, {0.0, 3.0}};
      std::size_t index = 0;
      shapes[index++] = new Rectangle({k_rect_cx, k_rect_cy}, k_rect_w, k_rect_h);
      shapes[index++] = new Rectangle({k_rect_lb, k_rect_lb}, {k_rect_rt, k_rect_rt});
      shapes[index++] = new Circle({k_circle_x, k_circle_y}, k_circle_r);
      shapes[index] = new Polygon(vertices, k_poly_count);
    }
  }
}

int main()
{
  const std::size_t count = 4;
  belykov::Shape* shapes[count] = {};
  int result = EXIT_FAILURE;
  try
  {
    belykov::createShapes(shapes);
    result = belykov::runDemo(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  return result;
}
