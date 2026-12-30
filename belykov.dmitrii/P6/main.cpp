#include "../common/shape-demo.hpp"
#include "../common/shapes/base-types.hpp"
#include "../common/shapes/circle.hpp"
#include "../common/shapes/composite-shape.hpp"
#include "../common/shapes/polygon.hpp"
#include "../common/shapes/rectangle.hpp"

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>

namespace belykov
{
  namespace
  {
    const double k_width = 10.0;
    const double k_height = 5.0;
    const double k_radius = 5.0;
    const point_t k_left_bottom = {-5.0, -5.0};
    const point_t k_right_top = {5.0, 5.0};
    const point_t k_rect_center = {2.0, 3.0};
    const point_t k_circle_center = {1.2, -2.14};
    const std::size_t k_circle_index = 2;

    void createShapes(CompositeShape& shapes)
    {
      const point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 3.0}, {0.0, 3.0}};
      const std::size_t vertex_count = sizeof(vertices) / sizeof(vertices[0]);
      shapes.append(Rectangle(k_left_bottom, k_right_top));
      shapes.preappend(Rectangle(k_rect_center, k_width, k_height));
      shapes.append(Polygon(vertices, vertex_count));
      shapes.add(k_circle_index, Circle(k_circle_center, k_radius));
    }
  }
}

int main()
{
  try
  {
    belykov::CompositeShape shapes;
    belykov::createShapes(shapes);
    return belykov::runDemo(shapes.data(), shapes.size());
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return EXIT_FAILURE;
  }
}
