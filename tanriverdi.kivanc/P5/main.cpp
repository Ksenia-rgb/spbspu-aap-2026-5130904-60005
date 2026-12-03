#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"

namespace tanriverdikivanc
{
  const int input_error = 1;
  const int runtime_error = 2;

  void checkShapes(const Shape* const* shapes, std::size_t count)
  {
    if (shapes == nullptr || count == 0)
    {
      throw std::invalid_argument("empty shape array");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      if (shapes[i] == nullptr)
      {
        throw std::invalid_argument("null shape pointer");
      }
    }
  }

  void checkValue(double value)
  {
    if (!std::isfinite(value))
    {
      throw std::overflow_error("floating-point overflow");
    }
  }

  void printRect(const rectangle_t& rect)
  {
    checkValue(rect.width);
    checkValue(rect.height);
    checkValue(rect.pos.x);
    checkValue(rect.pos.y);
    if (rect.width <= 0.0 || rect.height <= 0.0)
    {
      throw std::underflow_error("shape size is too small");
    }
    std::cout << "center (" << rect.pos.x << ", " << rect.pos.y << "), width " << rect.width << ", height "
              << rect.height << '\n';
  }

  void printInfo(const Shape* const* shapes, std::size_t count)
  {
    checkShapes(shapes, count);

    double total_area = 0.0;
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      checkValue(area);
      if (area <= 0.0)
      {
        throw std::underflow_error("shape area is too small");
      }
      total_area += area;
      checkValue(total_area);

      const rectangle_t rect = shapes[i]->getFrameRect();
      std::cout << "Shape " << i + 1 << ": area " << area << "\n  frame: ";
      printRect(rect);

      const double left = rect.pos.x - rect.width / 2.0;
      const double right = rect.pos.x + rect.width / 2.0;
      const double bottom = rect.pos.y - rect.height / 2.0;
      const double top = rect.pos.y + rect.height / 2.0;

      min_x = (i == 0) ? left : std::min(min_x, left);
      max_x = (i == 0) ? right : std::max(max_x, right);
      min_y = (i == 0) ? bottom : std::min(min_y, bottom);
      max_y = (i == 0) ? top : std::max(max_y, top);
    }

    std::cout << "Total area: " << total_area << "\nTotal frame: ";
    const point_t center{min_x / 2.0 + max_x / 2.0, min_y / 2.0 + max_y / 2.0};
    printRect({max_x - min_x, max_y - min_y, center});
  }

  void scaleAll(Shape* const* shapes, std::size_t count, const point_t& point, double factor)
  {
    checkShapes(shapes, count);
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("invalid scale factor");
    }

    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(point);
      const point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);
      shapes[i]->move((before.x - after.x) * factor, (before.y - after.y) * factor);
    }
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
