#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>

#include "base-types.hpp"
#include "circle.hpp"
#include "constants.hpp"
#include "diamond.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace laptev
{
  namespace constants
  {
    constexpr int error_code = 1;

    constexpr double rectangle_width = 10.0;
    constexpr double rectangle_height = 5.0;

    constexpr double circle_radius = 2.0;
    constexpr double circle_x = 5.0;
    constexpr double circle_y = 5.0;

    constexpr double diamond_horizontal = 4.0;
    constexpr double diamond_vertical = 6.0;
    constexpr double diamond_x = -5.0;
    constexpr double diamond_y = 2.0;
  }

  double getTotalArea(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      total_area += shapes[i]->getArea();
    }

    return total_area;
  }

  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first = shapes[0]->getFrameRect();

    double min_x = first.pos.x - first.width * constants::half;
    double max_x = first.pos.x + first.width * constants::half;
    double min_y = first.pos.y - first.height * constants::half;
    double max_y = first.pos.y + first.height * constants::half;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();

      min_x = std::min(min_x, rect.pos.x - rect.width * constants::half);
      max_x = std::max(max_x, rect.pos.x + rect.width * constants::half);
      min_y = std::min(min_y, rect.pos.y - rect.height * constants::half);
      max_y = std::max(max_y, rect.pos.y + rect.height * constants::half);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * constants::half, (min_y + max_y) * constants::half}};
  }

  void printShapesInfo(const Shape* const* shapes, const std::string* names, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();

      std::cout << "Shape: " << names[i] << '\n'
                << "  Area: " << shapes[i]->getArea() << '\n'
                << "  Bounding rectangle: "
                << "width=" << frame.width << ", height=" << frame.height << ", center=(" << frame.pos.x << ", "
                << frame.pos.y << ")\n";
    }

    const rectangle_t total_frame = getTotalFrameRect(shapes, count);

    std::cout << "--------------------------------------------------\n"
              << "Total area of all shapes: " << getTotalArea(shapes, count) << '\n'
              << "Overall bounding rectangle: "
              << "width=" << total_frame.width << ", height=" << total_frame.height << ", center=(" << total_frame.pos.x
              << ", " << total_frame.pos.y << ")\n\n";
  }

  void scaleShapeRelativeToPoint(Shape& shape, const point_t& center, double k)
  {
    const point_t shape_center = shape.getFrameRect().pos;

    const double dx = center.x + k * (shape_center.x - center.x) - shape_center.x;
    const double dy = center.y + k * (shape_center.y - center.y) - shape_center.y;

    shape.move(dx, dy);
    shape.scale(k);
  }

  void scaleShapesRelativeToPoint(Shape* const* shapes, std::size_t count, const point_t& center, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleShapeRelativeToPoint(*shapes[i], center, k);
    }
  }

  bool inputScalingParameters(point_t& scale_point, double& k)
  {
    std::cout << "Enter point coordinates (x y), "
              << "relative to which scaling will be performed: ";

    if (!(std::cin >> scale_point.x >> scale_point.y))
    {
      std::cerr << "Error entering point coordinates.\n";
      return false;
    }

    if (!std::isfinite(scale_point.x) || !std::isfinite(scale_point.y))
    {
      std::cerr << "Error: "
                << "coordinates must be finite numbers.\n";
      return false;
    }

    std::cout << "Enter scaling factor: ";

    if (!(std::cin >> k))
    {
      std::cerr << "Error entering "
                << "scaling factor.\n";
      return false;
    }

    if (!std::isfinite(k) || k <= 0.0)
    {
      std::cerr << "Error: scaling factor "
                << "must be finite and strictly positive.\n";
      return false;
    }

    return true;
  }
}

int main()
{
  try
  {
    laptev::Rectangle rectangle(laptev::constants::rectangle_width, laptev::constants::rectangle_height, {0.0, 0.0});

    laptev::Circle circle(laptev::constants::circle_radius, {laptev::constants::circle_x, laptev::constants::circle_y});

    laptev::Diamond diamond(laptev::constants::diamond_horizontal, laptev::constants::diamond_vertical,
        {laptev::constants::diamond_x, laptev::constants::diamond_y});

    laptev::Shape* shapes[] = {&rectangle, &circle, &diamond};

    const std::string names[] = {"Rectangle", "Circle", "Diamond"};

    const std::size_t shapes_count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "=== BEFORE SCALING ===\n";
    laptev::printShapesInfo(shapes, names, shapes_count);

    laptev::point_t scale_point{0.0, 0.0};
    double k = 0.0;

    if (!laptev::inputScalingParameters(scale_point, k))
    {
      return laptev::constants::error_code;
    }

    laptev::scaleShapesRelativeToPoint(shapes, shapes_count, scale_point, k);

    std::cout << "\n=== AFTER SCALING ===\n";
    laptev::printShapesInfo(shapes, names, shapes_count);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return laptev::constants::error_code;
  }

  return 0;
}
