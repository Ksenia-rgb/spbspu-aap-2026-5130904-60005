#include <bubble.hpp>
#include <cstddef>
#include <exception>
#include <iostream>
#include <rectangle.hpp>
#include <ring.hpp>
#include <shape-utils.hpp>
#include <vector>
#include "composite-shape.hpp"

namespace tanriverdikivanc
{
  std::vector< Shape* > collectShapes(CompositeShape& composite)
  {
    std::vector< Shape* > shapes;
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      shapes.push_back(&composite.at(i));
    }
    return shapes;
  }
}

int main()
{
  using namespace tanriverdikivanc;

  try
  {
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const point_t rectangle_center{1.0, 1.0};
    const point_t ring_center{-3.0, 2.0};
    const double ring_outer_radius = 3.0;
    const double ring_inner_radius = 1.0;
    const point_t bubble_center{5.0, -1.0};
    const double bubble_radius = 2.0;
    const point_t bubble_anchor{6.0, -1.0};

    CompositeShape composite;
    composite.append(Rectangle(rectangle_width, rectangle_height, rectangle_center));
    composite.append(Bubble(bubble_center, bubble_radius, bubble_anchor));
    composite.add(1, Ring(ring_center, ring_outer_radius, ring_inner_radius));

    std::vector< Shape* > shapes = collectShapes(composite);

    std::cout << "Before scaling:\n";
    printInfo(shapes.data(), shapes.size());

    point_t point{0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter point x, y and scale factor: ";
    if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0)
    {
      std::cerr << "Error: invalid scaling parameters\n";
      return input_error;
    }

    scaleAll(shapes.data(), shapes.size(), point, factor);

    std::cout << "After scaling:\n";
    printInfo(shapes.data(), shapes.size());
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return runtime_error;
  }

  return 0;
}
