#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/shapes/complexquad.hpp"
#include "../common/shapes/composite-shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/triangle.hpp"

namespace andrijchuk
{
  const int exitcode0 = 0;
  const int error_exitcode1 = 1;

  void scaleShape(Shape &shape, point_t pnt, double mult)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(pnt);
    const point_t after = shape.getFrameRect().pos;
    shape.scale(mult);
    shape.move(mult * (before.x - after.x), mult * (before.y - after.y));
  }

  void printRect(const rectangle_t &rect)
  {
    std::cout << "w = " << rect.width << ", h = " << rect.height;
    std::cout << ", pos = (" << rect.pos.x << ", " << rect.pos.y << ")\n";
  }

  void printComposite(const CompositeShape &comp, const char *const *names)
  {
    std::cout << "Areas:\n";
    for (std::size_t i = 0; i < comp.size(); i++)
    {
      std::cout << names[i] << ": " << comp.at(i).getArea() << '\n';
    }
    std::cout << "Total area: " << comp.getArea() << '\n';

    std::cout << "Frame rectangles:\n";
    for (std::size_t i = 0; i < comp.size(); i++)
    {
      std::cout << names[i] << ": ";
      printRect(comp.at(i).getFrameRect());
    }
    std::cout << "Total frame rectangle: ";
    printRect(comp.getFrameRect());
  }
}

int main()
{
  using namespace andrijchuk;

  try
  {
    const double rect_w = 4.0;
    const double rect_h = 2.0;
    const double tri_base = 6.0;
    const double tri_height = 3.0;
    const double quad_side = 4.0;

    const Rectangle rect(rect_w, rect_h, {0.0, 0.0});
    const Triangle triangle({0.0, 0.0}, {tri_base, 0.0}, {0.0, tri_height});
    const Complexquad quad({0.0, 0.0}, {quad_side, quad_side}, {quad_side, 0.0}, {0.0, quad_side});

    CompositeShape comp;
    comp.append(rect);
    comp.append(triangle);
    comp.append(quad);
    const char *const names[] = {"Rectangle", "Triangle", "Complexquad"};

    std::cout << "Before scaling:\n";
    printComposite(comp, names);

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

    scaleShape(comp, pnt, mult);

    std::cout << "After scaling:\n";
    printComposite(comp, names);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return error_exitcode1;
  }
  return exitcode0;
}
