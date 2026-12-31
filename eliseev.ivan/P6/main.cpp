#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/demo.hpp"
#include "../common/geometry.hpp"
#include "composite-shape.hpp"

namespace eliseev
{
  void printCompositeInfo(const CompositeShape& figures)
  {
    for (std::size_t i = 0; i < figures.size(); ++i)
    {
      printShapeInfo(figures.at(i), figureName(i));
    }
    printSummary(figures.getArea(), figures.getFrameRect());
  }
}

int main()
{
  using namespace eliseev;
  try
  {
    const Rectangle rect(WIDTH, HEIGHT, {0.0, 0.0});
    const Ellipse ellipse(RX, RY, {OFFSET, OFFSET});
    const Regular hexagon(ANGLES, RADIUS, {-OFFSET, -OFFSET});
    CompositeShape figures;
    figures.append(Figure< Rectangle >(rect));
    figures.append(Figure< Ellipse >(ellipse));
    figures.append(Figure< Regular >(hexagon));

    std::cout << "Before scaling:\n";
    printCompositeInfo(figures);
    point_t center = {0.0, 0.0};
    double k = 0.0;
    readScale(center, k);
    CompositeShape copy(figures);
    scaleShape(copy, center, k);
    std::cout << "\nAfter scaling by " << k << " around (" << center.x << ", " << center.y << "):\n";
    printCompositeInfo(copy);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
