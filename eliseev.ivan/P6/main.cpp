#include <cstddef>
#include <exception>
#include <iostream>

#include "composite-shape.hpp"
#include "shapes.hpp"

namespace eliseev
{
  void printShapeInfo(const Shape& shape, const char* name)
  {
    const rectangle_t frame = shape.getFrameRect();
    std::cout << name << ":\n"
              << "  Area: " << shape.getArea() << "\n"
              << "  FrameRect: pos(" << frame.pos.x << ", " << frame.pos.y << "), w=" << frame.width
              << ", h=" << frame.height << "\n";
  }

  void printCompositeInfo(const CompositeShape& shapes, const char* name)
  {
    std::cout << name << ":\n"
              << "  Count: " << shapes.size() << "\n"
              << "  Total area: " << shapes.getArea() << "\n";
    if (!shapes.empty())
    {
      const rectangle_t frame = shapes.getFrameRect();
      std::cout << "  FrameRect: pos(" << frame.pos.x << ", " << frame.pos.y << "), w=" << frame.width
                << ", h=" << frame.height << "\n";
    }
  }
}

int main()
{
  using namespace eliseev;

  try
  {
    Rectangle rectangle(10.0, 5.0, {0.0, 0.0});
    Ellipse ellipse(4.0, 2.0, {5.0, 5.0});
    Regular hexagon(6, 3.0, {-5.0, -5.0});

    CompositeShape inner;
    inner.append(ellipse);
    inner.append(hexagon);

    CompositeShape figures;
    figures.append(rectangle);

    std::cout << "Before scaling:\n";
    printCompositeInfo(figures, "Composite shape");

    double k = 1.0;

    std::cout << "Enter scale factor (k): ";
    if (!(std::cin >> k) || k <= 0.0)
    {
      std::cerr << "Error: scale factor must be positive\n";
      return 1;
    }

    figures.scale(k);

    std::cout << "\nAfter scaling by " << k << ":\n";
    printCompositeInfo(figures, "Composite shape");

    CompositeShape copy(figures);
    std::cout << "\nCopied composite shape:\n";
    printCompositeInfo(copy, "Copy");
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
