#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>

#include "../common/shapes/bubble.hpp"
#include "../common/shapes/diamond.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/CompositeShape.hpp"

namespace denisevich
{
  static void scalefigures(CompositeShape& array, std::size_t size, point_t position, double factor)
  {
    if (array.empty() || factor <= 0.0)
    {
      throw std::invalid_argument("Incorrect input");
    }
    for (std::size_t i = 0; i < size; ++i)
    {
      const point_t before = array.at(i).getFrameRect().pos;
      array.at(i).move(position);
      const point_t after = array.at(i).getFrameRect().pos;
      array.at(i).scale(factor);
      array.at(i).move(factor * (before.x - after.x), factor * (before.y - after.y));
    }
  }

  static double summareas(const CompositeShape& array, std::size_t size)
  {
    double sum = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
      sum += array.at(i).getArea();
    }
    return sum;
  }

  static void display(const CompositeShape& array, std::size_t size)
  {
    std::cout << "Areas: " << '\n';
    for (std::size_t i = 0; i < size; ++i)
    {
      std::cout << array.at(i).getArea() << ' ';
    }
    std::cout << '\n';
    std::cout << "Frames: " << '\n';
    for (std::size_t i = 0; i < size; ++i)
    {
      const rectangle_t frame = array.at(i).getFrameRect();
      const double x = frame.pos.x;
      const double y = frame.pos.y;
      const double w = frame.width;
      const double h = frame.height;
      std::cout << "x: " << x << " y: " << y << " w: " << w << " h: " << h << '\n';
    }
    std::cout << '\n';
  }

  static rectangle_t getbigframe(const CompositeShape& array, std::size_t k)
  {
    if (array.empty() || k == 0)
    {
      throw std::invalid_argument("getbigframe: wrong input");
    }
    const double half = 0.5;
    double maxx = std::numeric_limits< double >::lowest();
    double minx = std::numeric_limits< double >::max();
    double maxy = std::numeric_limits< double >::lowest();
    double miny = std::numeric_limits< double >::max();
    for (std::size_t i = 0; i < k; ++i)
    {
      const rectangle_t frame = array.at(i).getFrameRect();
      const double halfWidth = frame.width * half;
      const double halfHeight = frame.height * half;
      maxx = std::max(maxx, frame.pos.x + halfWidth);
      minx = std::min(minx, frame.pos.x - halfWidth);
      maxy = std::max(maxy, frame.pos.y + halfHeight);
      miny = std::min(miny, frame.pos.y - halfHeight);
    }
    const point_t center{minx + (maxx - minx) * half, miny + (maxy - miny) * half};
    return rectangle_t{center, maxx - minx, maxy - miny};
  }

  static void printframe(const rectangle_t& frame)
  {
    std::cout << "pos.x: " << frame.pos.x << " pos.y: " << frame.pos.y << '\n';
    std::cout << "width: " << frame.width << " height: " << frame.height << '\n';
  }
}

int main()
{
  using namespace denisevich;
  double x = 0.0;
  double y = 0.0;
  std::cout << "Please, specify the scale point" << '\n';
  try
  {
    if (!(std::cin >> x >> y))
    {
      throw std::invalid_argument("Input error");
    }
    std::cout << '\n';
    std::cout << "Scale: ";
    double scale = 0.0;
    if (!(std::cin >> scale) || scale <= 0.0)
    {
      throw std::invalid_argument("Input error");
    }
    std::cout << '\n';
    const std::size_t count = 3;
    const double number1 = 3.0;
    const double number2 = 7.0;
    const double number3 = 4.0;
    const double number4 = 5.0;
    const Rectangle rect{rectangle_t{point_t{number1, number2}, number3, number4}};
    const Bubble bub{point_t{number1, number4}, point_t{number3, number2}, number1};
    const Diamond d{number4, number2, point_t{number3, number3}};
    CompositeShape mainobject;
    mainobject.append(rect);
    mainobject.append(bub);
    mainobject.append(d);
    display(mainobject, count);
    std::cout << summareas(mainobject, count) << '\n';
    printframe(getbigframe(mainobject, count));
    std::cout << '\n';
    scalefigures(mainobject, count, point_t{x, y}, scale);
    display(mainobject, count);
    std::cout << summareas(mainobject, count) << '\n';
    printframe(getbigframe(mainobject, count));
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}
