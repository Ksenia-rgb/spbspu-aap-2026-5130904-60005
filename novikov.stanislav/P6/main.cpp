#include <cstddef>
#include <exception>
#include <iostream>

#include "../common/shapes/composite-shape.hpp"
#include "../common/shapes/polygon.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/triangle.hpp"

namespace novikov
{
  void scaleShape(Shape& shape, const point_t& pivot, double coefficient);
  void printShapes(const CompositeShape& composite);
}

void novikov::scaleShape(Shape& shape, const point_t& pivot, double coefficient)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(pivot);
  const point_t after = shape.getFrameRect().pos;

  const double dx = (after.x - before.x) * coefficient;
  const double dy = (after.y - before.y) * coefficient;

  shape.scale(coefficient);
  shape.move(-dx, -dy);
}

void novikov::printShapes(const CompositeShape& composite)
{
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    const Shape& shape = composite.get(i);
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Shape " << i + 1 << '\n';
    std::cout << "Area: " << shape.getArea() << '\n';
    std::cout << "Frame: " << frame.width << " x " << frame.height << '\n';
  }

  const rectangle_t overall = composite.getFrameRect();
  std::cout << "Total area: " << composite.getArea() << '\n';
  std::cout << "Overall frame: " << overall.width << " x " << overall.height << '\n';
}

int main()
{
  constexpr int ERROR_EXIT_CODE = 1;
  novikov::CompositeShape assembled;

  try
  {
    const double rectangle_width = 10.0;
    const double rectangle_height = 5.0;
    const novikov::point_t rectangle_center = {2.0, 3.0};
    assembled.append(novikov::Rectangle(rectangle_width, rectangle_height, rectangle_center));

    const std::size_t vertex_count = 5;
    const novikov::point_t vertices[vertex_count] = {{0.0, 0.0}, {4.0, 0.0}, {5.0, 3.0}, {2.0, 5.0}, {-1.0, 3.0}};
    assembled.preappend(novikov::Polygon(vertices, vertex_count));

    const novikov::point_t triangle_a = {0.0, 0.0};
    const novikov::point_t triangle_b = {4.0, 0.0};
    const novikov::point_t triangle_c = {2.0, 5.0};
    novikov::CompositeShape inner;
    inner.append(novikov::Triangle(triangle_a, triangle_b, triangle_c));
    assembled.add(1, inner);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return ERROR_EXIT_CODE;
  }

  novikov::CompositeShape composite(static_cast< novikov::CompositeShape&& >(assembled));

  std::cout << "Before scaling:\n";
  novikov::printShapes(composite);

  novikov::point_t pivot = {0.0, 0.0};
  double coefficient = 0.0;

  std::cout << "\nEnter scaling point x and y, then coefficient:\n";
  if (!(std::cin >> pivot.x >> pivot.y >> coefficient) || (coefficient <= 0.0))
  {
    std::cerr << "Invalid scaling parameters\n";
    return ERROR_EXIT_CODE;
  }

  try
  {
    novikov::scaleShape(composite, pivot, coefficient);
    std::cout << "\nAfter scaling:\n";
    novikov::printShapes(composite);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return ERROR_EXIT_CODE;
  }

  return 0;
}
