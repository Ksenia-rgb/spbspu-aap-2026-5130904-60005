#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/geometry.hpp"
#include "../common/demo.hpp"

namespace eliseev
{
  void printAllShapes(const Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      return;
    }
    double total_area = 0.0;
    rectangle_t frame = shapes[0]->getFrameRect();
    for (std::size_t i = 0; i < count; ++i)
    {
      printShapeInfo(*shapes[i], figureName(i));
      total_area += shapes[i]->getArea();
      if (i != 0)
      {
        frame = joinFrames(frame, shapes[i]->getFrameRect());
      }
    }
    printSummary(total_area, frame);
  }

  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& center, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleShape(*shapes[i], center, k);
    }
  }
}

int main()
{
  using namespace eliseev;
  try
  {
    Rectangle rect(WIDTH, HEIGHT, {0.0, 0.0});
    Ellipse ellipse(RX, RY, {OFFSET, OFFSET});
    Regular hexagon(ANGLES, RADIUS, {-OFFSET, -OFFSET});
    Shape* const shapes[] = {&rect, &ellipse, &hexagon};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    printAllShapes(shapes, count);
    point_t center = {0.0, 0.0};
    double k = 0.0;
    readScale(center, k);
    scaleShapes(shapes, count, center, k);
    std::cout << "\nAfter scaling by " << k << " around (" << center.x << ", " << center.y << "):\n";
    printAllShapes(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
