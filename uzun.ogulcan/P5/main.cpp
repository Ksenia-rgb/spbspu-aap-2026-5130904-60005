#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <new>
#include <stdexcept>
#include "../common/shapes/base-types.hpp"
#include "../common/shapes/concave.hpp"
#include "../common/shapes/polygon.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/shape.hpp"

namespace uzun
{
  const int input_error_code = 1;
  const int shape_error_code = 2;

  rectangle_t getTotalFrame(const Shape *const *shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / 2;
    double max_x = first.pos.x + first.width / 2;
    double min_y = first.pos.y - first.height / 2;
    double max_y = first.pos.y + first.height / 2;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / 2);
      max_x = std::max(max_x, frame.pos.x + frame.width / 2);
      min_y = std::min(min_y, frame.pos.y - frame.height / 2);
      max_y = std::max(max_y, frame.pos.y + frame.height / 2);
    }
    const point_t center = {(min_x + max_x) / 2, (min_y + max_y) / 2};
    return {max_x - min_x, max_y - min_y, center};
  }

  bool isFiniteFrame(const rectangle_t &frame)
  {
    return std::isfinite(frame.width) && std::isfinite(frame.height) && std::isfinite(frame.pos.x)
        && std::isfinite(frame.pos.y);
  }

  bool hasFiniteParams(const Shape *const *shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      if (!std::isfinite(area) || !isFiniteFrame(shapes[i]->getFrameRect()))
      {
        return false;
      }
      total_area += area;
    }
    return std::isfinite(total_area) && isFiniteFrame(getTotalFrame(shapes, count));
  }

  void printFrame(std::ostream &output, const rectangle_t &frame)
  {
    output << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y;
  }

  void printShapes(std::ostream &output, const Shape *const *shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      output << area << ' ';
      printFrame(output, shapes[i]->getFrameRect());
      output << '\n';
    }
    output << total_area << '\n';
    printFrame(output, getTotalFrame(shapes, count));
    output << '\n';
  }

  void scaleFromPoint(Shape &shape, point_t origin, double factor)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(origin);
    const point_t after = shape.getFrameRect().pos;
    const double dx = after.x - before.x;
    const double dy = after.y - before.y;
    shape.scale(factor);
    shape.move(-dx * factor, -dy * factor);
  }

  void scaleAll(Shape *const *shapes, std::size_t count, point_t origin, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], origin, factor);
    }
  }

  bool isRestOfLineEmpty(std::istream &input)
  {
    char symbol = 0;
    while (input.get(symbol) && symbol != '\n')
    {
      if (!std::isspace(static_cast< unsigned char >(symbol)))
      {
        return false;
      }
    }
    return true;
  }

  bool readScaleParams(std::istream &input, point_t &origin, double &factor)
  {
    if (!(input >> origin.x >> origin.y >> factor))
    {
      return false;
    }
    return isRestOfLineEmpty(input);
  }
}

int main()
{
  try
  {
    const uzun::point_t rectangle_center = {5.0, -0.3};
    const double rectangle_width = 10.0;
    const double rectangle_height = 30.0;
    uzun::Rectangle rectangle(rectangle_center, rectangle_width, rectangle_height);
    const uzun::point_t concave_points[] = {{0.0, 0.0}, {6.0, 0.0}, {3.0, 6.0}, {3.0, 2.0}};
    uzun::Concave concave(concave_points[0], concave_points[1], concave_points[2], concave_points[3]);
    const uzun::point_t polygon_points[] = {{-4.0, -2.0}, {0.0, -4.0}, {4.0, -1.0}, {2.0, 3.0}, {-3.0, 2.0}};
    const std::size_t polygon_size = sizeof(polygon_points) / sizeof(polygon_points[0]);
    uzun::Polygon polygon(polygon_points, polygon_size);

    uzun::Shape *const shapes[] = {&rectangle, &concave, &polygon};
    const std::size_t shapes_count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::fixed << std::setprecision(1);
    uzun::printShapes(std::cout, shapes, shapes_count);

    uzun::point_t origin = {0.0, 0.0};
    double factor = 0.0;
    if (!uzun::readScaleParams(std::cin, origin, factor))
    {
      std::cerr << "Invalid input: expected x y factor\n";
      return uzun::input_error_code;
    }
    if (!(factor > 0.0))
    {
      std::cerr << "Invalid input: scale factor must be positive\n";
      return uzun::input_error_code;
    }

    uzun::scaleAll(shapes, shapes_count, origin, factor);
    if (!uzun::hasFiniteParams(shapes, shapes_count))
    {
      std::cerr << "Invalid input: scaling result is out of range\n";
      return uzun::input_error_code;
    }
    uzun::printShapes(std::cout, shapes, shapes_count);
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Memory allocation error\n";
    return uzun::shape_error_code;
  }
  catch (const std::invalid_argument &error)
  {
    std::cerr << error.what() << '\n';
    return uzun::shape_error_code;
  }
  return 0;
}
