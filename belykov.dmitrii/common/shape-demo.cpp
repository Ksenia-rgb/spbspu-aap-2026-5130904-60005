#include "shape-demo.hpp"
#include "shapes/base-types.hpp"
#include "shapes/shape.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>

namespace belykov
{
  namespace
  {
    const double k_half = 2.0;

    void printShape(const Shape* shape)
    {
      const rectangle_t frame = shape->getFrameRect();
      std::cout << shape->getArea() << " " << frame.width << " " << frame.height << " " << frame.pos.x << " "
                << frame.pos.y << "\n";
    }

    void printShapesInfo(const Shape* const* shapes, std::size_t count)
    {
      double total_area = 0.0;
      const rectangle_t first = shapes[0]->getFrameRect();
      double min_x = first.pos.x - first.width / k_half;
      double max_x = first.pos.x + first.width / k_half;
      double min_y = first.pos.y - first.height / k_half;
      double max_y = first.pos.y + first.height / k_half;

      for (std::size_t i = 0; i < count; ++i)
      {
        printShape(shapes[i]);
        total_area += shapes[i]->getArea();

        const rectangle_t frame = shapes[i]->getFrameRect();
        const double left = frame.pos.x - frame.width / k_half;
        const double right = frame.pos.x + frame.width / k_half;
        const double bottom = frame.pos.y - frame.height / k_half;
        const double top = frame.pos.y + frame.height / k_half;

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

      std::cout << total_area << " " << max_x - min_x << " " << max_y - min_y << " " << (min_x + max_x) / k_half << " "
                << (min_y + max_y) / k_half << "\n";
    }

    void scaleAll(Shape* const* shapes, std::size_t count, const point_t& pivot, double coefficient)
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        const point_t before = shapes[i]->getFrameRect().pos;
        shapes[i]->move(pivot);
        const point_t after = shapes[i]->getFrameRect().pos;
        shapes[i]->scale(coefficient);
        shapes[i]->move((before.x - after.x) * coefficient, (before.y - after.y) * coefficient);
      }
    }
  }

  int runDemo(Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      std::cerr << "No shapes\n";
      return EXIT_FAILURE;
    }
    printShapesInfo(shapes, count);
    point_t pivot = {0.0, 0.0};
    double coefficient = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> coefficient) || coefficient <= 0.0)
    {
      std::cerr << "Invalid input\n";
      return EXIT_FAILURE;
    }
    scaleAll(shapes, count, pivot, coefficient);
    printShapesInfo(shapes, count);
    return EXIT_SUCCESS;
  }
}
