#include <cstddef>
#include <iostream>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/diamond.hpp"
#include "../common/triangle.hpp"

namespace nekhorukov
{
  const double kHalf = 0.5;

  const double kRect1X = 5.0;
  const double kRect1Y = -0.3;
  const double kRect1Width = 10.0;
  const double kRect1Height = 30.0;

  const double kRect2X = 1.2;
  const double kRect2Y = -2.14;
  const double kRect2Width = 5.0;
  const double kRect2Height = 12.25;

  const double kDiamondDiagX = 6.0;
  const double kDiamondDiagY = 8.0;

  const double kTriangleBX = 4.0;
  const double kTriangleCY = 3.0;

  const int kInputError = 1;

  static void printShapes(Shape *const *shapes, const char *const *names, std::size_t len)
  {
    double total_area = 0.0;
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;
    for (std::size_t i = 0; i < len; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << names[i] << ": area=" << area << " frame=(x=" << frame.pos.x << ", y=" << frame.pos.y
                << ", w=" << frame.width << ", h=" << frame.height << ")\n";
      const double left = frame.pos.x - frame.width * kHalf;
      const double right = frame.pos.x + frame.width * kHalf;
      const double bottom = frame.pos.y - frame.height * kHalf;
      const double top = frame.pos.y + frame.height * kHalf;
      if (i == 0)
      {
        min_x = left;
        max_x = right;
        min_y = bottom;
        max_y = top;
      }
      else
      {
        if (left < min_x)
        {
          min_x = left;
        }
        if (right > max_x)
        {
          max_x = right;
        }
        if (bottom < min_y)
        {
          min_y = bottom;
        }
        if (top > max_y)
        {
          max_y = top;
        }
      }
    }
    std::cout << "Total area=" << total_area << "\n";
    std::cout << "Total frame=(x=" << (min_x + max_x) * kHalf << ", y=" << (min_y + max_y) * kHalf
              << ", w=" << max_x - min_x << ", h=" << max_y - min_y << ")\n";
  }

  static void scaleAboutPoint(Shape &shape, const point_t &point, double coefficient)
  {
    const rectangle_t before = shape.getFrameRect();
    shape.scale(coefficient);
    const rectangle_t after = shape.getFrameRect();
    const double dx = (point.x - after.pos.x) + coefficient * (before.pos.x - point.x);
    const double dy = (point.y - after.pos.y) + coefficient * (before.pos.y - point.y);
    shape.move(dx, dy);
  }
}

int main()
{
  using namespace nekhorukov;
  Rectangle rect1({kRect1X, kRect1Y}, kRect1Width, kRect1Height);
  Rectangle rect2({kRect2X, kRect2Y}, kRect2Width, kRect2Height);
  Diamond diamond({0.0, 0.0}, kDiamondDiagX, kDiamondDiagY);
  Triangle triangle({0.0, 0.0}, {kTriangleBX, 0.0}, {0.0, kTriangleCY});
  Shape *const shapes[] = {&rect1, &rect2, &diamond, &triangle};
  const char *const names[] = {"Rectangle1", "Rectangle2", "Diamond", "Triangle"};
  const std::size_t len = 4;

  printShapes(shapes, names, len);

  double x = 0.0;
  double y = 0.0;
  double coefficient = 0.0;
  if (!(std::cin >> x >> y >> coefficient))
  {
    std::cerr << "invalid input\n";
    return kInputError;
  }
  if (coefficient <= 0.0)
  {
    std::cerr << "scale coefficient must be positive\n";
    return kInputError;
  }
  const point_t center{x, y};
  for (std::size_t i = 0; i < len; ++i)
  {
    scaleAboutPoint(*shapes[i], center, coefficient);
  }
  printShapes(shapes, names, len);
  return 0;
}
