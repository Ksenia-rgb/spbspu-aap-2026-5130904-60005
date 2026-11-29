#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/shapes/complexquad.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/triangle.hpp"

namespace andrijchuk
{
  const int exitcode0 = 0;
  const int error_exitcode1 = 1;

  void scaleShapes(Shape *const *shapes, std::size_t count, point_t pnt, double mult)
  {
    for (std::size_t i = 0; i < count; i++)
    {
      point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(pnt);
      point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(mult);
      shapes[i]->move(mult * (before.x - after.x), mult * (before.y - after.y));
    }
  }

  void printRect(const rectangle_t &rect)
  {
    std::cout << "w = " << rect.width << ", h = " << rect.height;
    std::cout << ", pos = (" << rect.pos.x << ", " << rect.pos.y << ")\n";
  }

  void printShapes(const Shape *const *shapes, const char *const *names, std::size_t count)
  {
    double total_area = 0.0;
    std::cout << "Areas:\n";
    for (std::size_t i = 0; i < count; i++)
    {
      double area = shapes[i]->getArea();
      total_area += area;
      std::cout << names[i] << ": " << area << '\n';
    }
    std::cout << "Total area: " << total_area << '\n';

    rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;

    std::cout << "Frame rectangles:\n";
    for (std::size_t i = 0; i < count; i++)
    {
      rectangle_t rect = shapes[i]->getFrameRect();
      std::cout << names[i] << ": ";
      printRect(rect);

      double rect_left = rect.pos.x - rect.width / 2;
      left = rect_left < left ? rect_left : left;
      double rect_right = rect.pos.x + rect.width / 2;
      right = rect_right > right ? rect_right : right;
      double rect_bottom = rect.pos.y - rect.height / 2;
      bottom = rect_bottom < bottom ? rect_bottom : bottom;
      double rect_top = rect.pos.y + rect.height / 2;
      top = rect_top > top ? rect_top : top;
    }

    std::cout << "Total frame rectangle: ";
    printRect({right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}});
  }
}

int main()
{
  using namespace andrijchuk;

  try
  {
    Rectangle rect(4.0, 2.0, {0.0, 0.0});
    Triangle triangle({0.0, 0.0}, {6.0, 0.0}, {0.0, 3.0});
    Complexquad quad({0.0, 0.0}, {4.0, 4.0}, {4.0, 0.0}, {0.0, 4.0});

    const std::size_t count = 3;
    Shape *shapes[count] = {&rect, &triangle, &quad};
    const char *const names[count] = {"Rectangle", "Triangle", "Complexquad"};

    std::cout << "Before scaling:\n";
    printShapes(shapes, names, count);

    point_t pnt = {0.0, 0.0};
    double mult = 0.0;
    std::cout << "Enter point and mult:\n";
    if (!(std::cin >> pnt.x >> pnt.y >> mult))
    {
      std::cerr << "Incorrect input\n";
      return error_exitcode1;
    }
    if (mult <= min_mult)
    {
      std::cerr << "Multiplier is not positive\n";
      return error_exitcode1;
    }

    scaleShapes(shapes, count, pnt, mult);

    std::cout << "After scaling:\n";
    printShapes(shapes, names, count);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return error_exitcode1;
  }
  return exitcode0;
}
