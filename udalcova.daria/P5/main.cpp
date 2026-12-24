#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"

namespace udalcova
{
  void scaleShape(Shape & shape, const point_t & point, const double k)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(point_t{0, 0});
    const point_t moved = shape.getFrameRect().pos;
    const double dx = before.x - moved.x;
    const double dy = before.y - moved.y;
    shape.scale(k);
    shape.move(dx * k + point.x * (1 - k), dy * k + point.y * (1 - k));
  }

  void scaleAll(Shape * const * const shapes, const std::size_t count, const point_t & point, const double k)
  {
    if (shapes == nullptr || count == 0)
    {
      throw std::invalid_argument("Empty array");
    }
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Wrong scale");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleShape(*shapes[i], point, k);
    }
  }

  double sumArea(const Shape * const * const shapes, const std::size_t count)
  {
    double total = 0;
    for (std::size_t i = 0; i < count; ++i)
    {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t totalFrame(const Shape * const * const shapes, const std::size_t count)
  {
    if (shapes == nullptr || count == 0)
    {
      throw std::invalid_argument("Empty array");
    }
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / 2;
    double max_x = first.pos.x + first.width / 2;
    double min_y = first.pos.y - first.height / 2;
    double max_y = first.pos.y + first.height / 2;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      if (frame.pos.x - frame.width / 2 < min_x)
      {
        min_x = frame.pos.x - frame.width / 2;
      }
      if (frame.pos.x + frame.width / 2 > max_x)
      {
        max_x = frame.pos.x + frame.width / 2;
      }
      if (frame.pos.y - frame.height / 2 < min_y)
      {
        min_y = frame.pos.y - frame.height / 2;
      }
      if (frame.pos.y + frame.height / 2 > max_y)
      {
        max_y = frame.pos.y + frame.height / 2;
      }
    }
    return rectangle_t{max_x - min_x, max_y - min_y, point_t{(min_x + max_x) / 2, (min_y + max_y) / 2}};
  }

  void printRect(std::ostream & out, const rectangle_t & rect)
  {
    out << "(" << rect.width << ", " << rect.height << ", [" << rect.pos.x << ", " << rect.pos.y << "])";
  }

  void printAll(
      std::ostream & out, const Shape * const * const shapes, const char * const * const names, const std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      out << " " << names[i] << ": area = " << shapes[i]->getArea() << ", frame = ";
      printRect(out, shapes[i]->getFrameRect());
      out << "\n";
    }
    out << " Total area = " << sumArea(shapes, count) << "\n";
    out << " Total frame = ";
    printRect(out, totalFrame(shapes, count));
    out << "\n";
  }
}

int main()
{
  try
  {
    udalcova::Rectangle rect(4, 2, {1, 2});
    udalcova::Square square({-2, 3}, 3);
    constexpr udalcova::point_t bubblePos{1.0, 6.0};
    constexpr udalcova::point_t bubbleCenter{1.5, 6.5};
    constexpr double bubbleRadius = 2.0;
    udalcova::Bubble bubble(bubblePos, bubbleCenter, bubbleRadius);

    udalcova::Shape * const shapes[3] = {&rect, &square, &bubble};
    const char * const names[3] = {"R", "S", "B"};

    std::cout << "Before:\n";
    udalcova::printAll(std::cout, shapes, names, 3);
    std::cout << "Enter x, y and scale:\n";

    udalcova::point_t point{0, 0};
    double k = 0;
    if (!(std::cin >> point.x >> point.y >> k))
    {
      std::cerr << "Input error\n";
      return 1;
    }
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0)
    {
      std::cerr << "Wrong scale\n";
      return 1;
    }

    udalcova::scaleAll(shapes, 3, point, k);
    std::cout << "After:\n";
    udalcova::printAll(std::cout, shapes, names, 3);
  }
  catch (const std::exception & err)
  {
    std::cerr << err.what() << "\n";
    return 1;
  }
  return 0;
}
