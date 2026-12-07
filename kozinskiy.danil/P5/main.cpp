#include "../common/shapes/complexquad.hpp"
#include "../common/shapes/ellipse.hpp"
#include "../common/shapes/rectangle.hpp"
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>

namespace kozinskiy
{
  bool readNumber(std::istream& input, double& value)
  {
    if (!(input >> value) || !std::isfinite(value))
    {
      return false;
    }
    const int next = input.peek();
    return next == std::istream::traits_type::eof() || next == ' ' || next == '\t' || next == '\n' || next == '\r'
        || next == '\f' || next == '\v';
  }

  void scaleAll(Shape* const shapes[], std::size_t count, point_t origin, double factor)
  {
    if (factor == 1.0)
    {
      return;
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      Shape& shape = *shapes[i];
      const point_t before = shape.getFrameRect().pos;
      shape.scale(factor);
      const point_t after = shape.getFrameRect().pos;
      const double target_x = origin.x + factor * (before.x - origin.x);
      const double target_y = origin.y + factor * (before.y - origin.y);
      shape.move(target_x - after.x, target_y - after.y);
    }
  }

  void printFrame(rectangle_t frame)
  {
    std::cout << "width=" << frame.width << " height=" << frame.height << " center=(" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }

  void printShapes(Shape* const shapes[], std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x;
    double right = first.pos.x;
    double bottom = first.pos.y;
    double top = first.pos.y;
    double total_area = 0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;
      left = std::fmin(left, frame.pos.x - frame.width / 2);
      right = std::fmax(right, frame.pos.x + frame.width / 2);
      bottom = std::fmin(bottom, frame.pos.y - frame.height / 2);
      top = std::fmax(top, frame.pos.y + frame.height / 2);
      std::cout << "Shape " << i + 1 << " area=" << area << " ";
      printFrame(frame);
    }
    std::cout << "Total area=" << total_area << "\nOverall frame ";
    printFrame({right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}});
  }
}

int main()
{
  using namespace kozinskiy;
  point_t origin{};
  double factor = 0;
  std::cout << "Enter x y factor:\n";
  if (!readNumber(std::cin, origin.x) || !readNumber(std::cin, origin.y) || !readNumber(std::cin, factor)
      || factor <= 0)
  {
    std::cerr << "Expected two coordinates and a positive scale factor\n";
    return 1;
  }

  try
  {
    Rectangle rectangle({1, 2}, 4, 2);
    Ellipse ellipse({-2, 1}, 3, 1);
    constexpr double extent = 6.0;
    Complexquad quad({0, 0}, {extent, extent}, {0, extent}, {3, 0});
    Shape* shapes[] = {&rectangle, &ellipse, &quad};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);
    std::cout << "Before scaling (Rectangle, Ellipse, Complexquad)\n";
    printShapes(shapes, count);
    scaleAll(shapes, count, origin, factor);
    std::cout << "After scaling\n";
    printShapes(shapes, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
