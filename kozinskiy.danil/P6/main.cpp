#include "../common/shapes/composite-shape.hpp"
#include "../common/shapes/complexquad.hpp"
#include "../common/shapes/ellipse.hpp"
#include "../common/shapes/rectangle.hpp"
#include <algorithm>
#include <cmath>
#include <cctype>
#include <exception>
#include <iostream>

namespace kozinskiy
{
  namespace
  {
    bool readNumber(std::istream& input, double& value)
    {
      if (!(input >> value) || !std::isfinite(value))
      {
        return false;
      }
      if (input.eof())
      {
        return true;
      }
      const int next = input.peek();
      return next == std::istream::traits_type::eof() || std::isspace(next);
    }

    rectangle_t enclose(rectangle_t a, rectangle_t b)
    {
      const double left = std::min(a.pos.x - a.width / 2, b.pos.x - b.width / 2);
      const double right = std::max(a.pos.x + a.width / 2, b.pos.x + b.width / 2);
      const double bottom = std::min(a.pos.y - a.height / 2, b.pos.y - b.height / 2);
      const double top = std::max(a.pos.y + a.height / 2, b.pos.y + b.height / 2);
      return {right - left, top - bottom, {left / 2 + right / 2, bottom / 2 + top / 2}};
    }

    void printFrame(rectangle_t frame)
    {
      std::cout << "width=" << frame.width << " height=" << frame.height << " center=(" << frame.pos.x << ", "
                << frame.pos.y << ")\n";
    }

    void printShapes(const CompositeShape& shapes)
    {
      double total = 0;
      rectangle_t overall{};
      if (!shapes.empty())
      {
        overall = shapes.first().getFrameRect();
      }
      for (std::size_t index = 0; index < shapes.size(); ++index)
      {
        const Shape& shape = shapes.get(index);
        const double area = shape.getArea();
        const rectangle_t frame = shape.getFrameRect();
        total += area;
        overall = enclose(overall, frame);
        std::cout << "Shape " << index + 1 << " area=" << area << ' ';
        printFrame(frame);
      }
      std::cout << "Total area=" << total << "\nOverall frame ";
      printFrame(overall);
    }

    void scaleAll(CompositeShape& shapes, point_t pivot, double factor)
    {
      if (factor == 1)
      {
        return;
      }
      for (std::size_t index = 0; index < shapes.size(); ++index)
      {
        Shape& shape = shapes.get(index);
        const point_t previous = shape.getFrameRect().pos;
        shape.scale(factor);
        const point_t current = shape.getFrameRect().pos;
        const double dx = std::fma(factor - 1, previous.x - pivot.x, previous.x - current.x);
        const double dy = std::fma(factor - 1, previous.y - pivot.y, previous.y - current.y);
        shape.move(dx, dy);
      }
    }
  }
}

int main()
{
  using namespace kozinskiy;
  constexpr int errorCode = 1;
  point_t pivot{};
  double factor = 0;
  std::cout << "Enter x y factor:\n";
  if (!readNumber(std::cin, pivot.x) || !readNumber(std::cin, pivot.y) || !readNumber(std::cin, factor) || factor <= 0)
  {
    std::cerr << "Expected two coordinates and a positive scale factor\n";
    return errorCode;
  }

  try
  {
    CompositeShape shapes;
    shapes.append(Rectangle({1, 2}, 4, 2));
    shapes.append(Ellipse({-2, 1}, 3, 1));
    constexpr double extent = 6.0;
    shapes.append(Complexquad({0, 0}, {extent, extent}, {0, extent}, {3, 0}));

    std::cout << "Before scaling (Rectangle, Ellipse, Complexquad)\n";
    printShapes(shapes);
    scaleAll(shapes, pivot, factor);
    std::cout << "After scaling\n";
    printShapes(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return errorCode;
  }
}
