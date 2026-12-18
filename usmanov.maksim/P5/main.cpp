#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
#include <cstddef>
#include <new>
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/regular.hpp"

namespace usmanov
{
  void printShapesInfo(std::ostream &out, const Shape *const *shapes, std::size_t count)
  {
    double total_area = 0.0;
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;
    bool has_valid = false;

    for (std::size_t i = 0; i < count; ++i)
    {
      if (shapes[i] == nullptr)
      {
        continue;
      }
      const double area = shapes[i]->getArea();
      const rectangle_t rect = shapes[i]->getFrameRect();
      total_area += area;

      const double left = rect.pos.x - rect.width / 2.0;
      const double right = rect.pos.x + rect.width / 2.0;
      const double bottom = rect.pos.y - rect.height / 2.0;
      const double top = rect.pos.y + rect.height / 2.0;

      if (!has_valid)
      {
        min_x = left;
        max_x = right;
        min_y = bottom;
        max_y = top;
        has_valid = true;
      }
      else
      {
        min_x = std::min(min_x, left);
        max_x = std::max(max_x, right);
        min_y = std::min(min_y, bottom);
        max_y = std::max(max_y, top);
      }

      out << "Shape " << i + 1 << " area: " << area
          << ", frame: [" << rect.width << "x" << rect.height
          << " at (" << rect.pos.x << ", " << rect.pos.y << ")]\n";
    }

    out << "Total area: " << total_area << "\n";
    if (has_valid)
    {
      const double total_w = max_x - min_x;
      const double total_h = max_y - min_y;
      const point_t total_pos = {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0};
      out << "Bounding frame: [" << total_w << "x" << total_h
          << " at (" << total_pos.x << ", " << total_pos.y << ")]\n";
    }
  }

  void clearShapes(Shape **shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  const std::size_t shapes_count = 4;
  usmanov::Shape *shapes[shapes_count] = {nullptr, nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new usmanov::Rectangle(4.0, 2.0, {1.0, 1.0});
    shapes[1] = new usmanov::Rectangle({-2.0, -2.0}, {0.0, 0.0});
    shapes[2] = new usmanov::Ring(1.0, 3.0, {0.0, 0.0});
    shapes[3] = new usmanov::Regular(6, 2.0, {2.0, -1.0});

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "--- Before scale ---\n";
    usmanov::printShapesInfo(std::cout, shapes, shapes_count);

    double sx = 0.0;
    double sy = 0.0;
    double k = 0.0;
    if (!(std::cin >> sx >> sy >> k))
    {
      usmanov::clearShapes(shapes, shapes_count);
      std::cerr << "Invalid scale parameters input\n";
      return 1;
    }

    usmanov::scaleShapes(shapes, shapes_count, {sx, sy}, k);
    usmanov::clearShapes(shapes, shapes_count);
  }
  catch (const std::exception &e)
    return 1;
  }

  return 0;
}
  {
    usmanov::clearShapes(shapes, shapes_count);
    std::cerr << e.what() << "\n";

    usmanov::printShapesInfo(std::cout, shapes, shapes_count);


