#include <bubble.hpp>
#include <cstddef>
#include <exception>
#include <iostream>
#include <rectangle.hpp>
#include <ring.hpp>
#include <shape-utils.hpp>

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

    Rectangle rectangle(rectangle_width, rectangle_height, rectangle_center);
    Ring ring(ring_center, ring_outer_radius, ring_inner_radius);
    Bubble bubble(bubble_center, bubble_radius, bubble_anchor);

    Shape* shapes[] = {&rectangle, &ring, &bubble};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    printInfo(shapes, count);

    point_t point{0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter point x, y and scale factor: ";
    if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0)
    {
      std::cerr << "Error: invalid scaling parameters\n";
      return input_error;
    }

    scaleAll(shapes, count, point, factor);

    std::cout << "After scaling:\n";
    printInfo(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return runtime_error;
  }

  return 0;
}
