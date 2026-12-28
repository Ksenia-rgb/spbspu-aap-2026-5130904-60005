#include "../common/shapes/concave.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/rubber.hpp"
#include "composite.hpp"
#include <iostream>
#include <stdexcept>

namespace demyanov
{
  void scaleShapes(Composite &shapes, point_t scale_point, double k)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.at(i);
      const point_t pos = shape.getFrameRect().pos;
      const double new_x = scale_point.x + (pos.x - scale_point.x) * k;
      const double new_y = scale_point.y + (pos.y - scale_point.y) * k;
      shape.scale(k);
      const point_t scaled_pos = shape.getFrameRect().pos;
      shape.move(new_x - scaled_pos.x, new_y - scaled_pos.y);
    }
  }

  rectangle_t getTotalFrame(const Composite &shapes)
  {
    if (shapes.empty())
    {
      throw std::out_of_range("Cannot calculate frame of an empty composite");
    }

    const rectangle_t frame1 = shapes.first().getFrameRect();
    double min_x = frame1.pos.x - frame1.width / 2;
    double max_x = frame1.pos.x + frame1.width / 2;
    double min_y = frame1.pos.y - frame1.height / 2;
    double max_y = frame1.pos.y + frame1.height / 2;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.at(i).getFrameRect();
      const double left_x = frame.pos.x - frame.width / 2;
      const double right_x = frame.pos.x + frame.width / 2;
      const double bottom_y = frame.pos.y - frame.height / 2;
      const double top_y = frame.pos.y + frame.height / 2;

      if (left_x < min_x)
      {
        min_x = left_x;
      }
      if (right_x > max_x)
      {
        max_x = right_x;
      }
      if (bottom_y < min_y)
      {
        min_y = bottom_y;
      }
      if (top_y > max_y)
      {
        max_y = top_y;
      }
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t pos = {(min_x + max_x) / 2, (min_y + max_y) / 2};
    return rectangle_t{width, height, pos};
  }

  void printShapes(const Composite &shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.at(i).getArea();
      std::cout << area << "\n";
      total_area += area;
    }
    std::cout << total_area << "\n";

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.at(i);
      const rectangle_t frame = shape.getFrameRect();
      std::cout << frame.width << " " << frame.height << " " << frame.pos.x << " " << frame.pos.y << " "
                << shape.getArea() << "\n";
    }

    const rectangle_t total_frame = getTotalFrame(shapes);
    std::cout << total_frame.width << " " << total_frame.height << " " << total_frame.pos.x << " " << total_frame.pos.y
              << "\n";
  }
}

int main()
{
  using demyanov::Composite;
  using demyanov::Concave;
  using demyanov::point_t;
  using demyanov::Rectangle;
  using demyanov::Rubber;

  constexpr double rectangle_width = 5.0;
  constexpr double rectangle_height = 3.0;
  constexpr double big_radius = 5.0;
  constexpr double small_radius = 2.0;

  const point_t pos = {0.0, 0.0};
  const Rectangle rectangle(rectangle_width, rectangle_height, pos);

  const point_t big_center = {0.0, 0.0};
  const point_t small_center = {1.0, 0.0};
  const Rubber rubber{big_radius, small_radius, big_center, small_center};

  const point_t p1 = {1.0, 1.0};
  const point_t p2 = {0.0, 0.0};
  const point_t p3 = {4.0, 0.0};
  const point_t p4 = {0.0, 4.0};
  const Concave concave{p1, p2, p3, p4};

  Composite shapes;
  shapes.append(rectangle);
  shapes.append(rubber);
  shapes.append(concave);

  demyanov::printShapes(shapes);

  try
  {
    point_t scale_point;
    double k = 0.0;
    if (!(std::cin >> scale_point.x >> scale_point.y >> k))
    {
      throw std::invalid_argument("Invalid input");
    }
    if (k <= 0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    demyanov::scaleShapes(shapes, scale_point, k);
    demyanov::printShapes(shapes);
  }
  catch (const std::invalid_argument &error)
  {
    std::cerr << error.what() << "\n";
    return 1;
  }

  return 0;
}
