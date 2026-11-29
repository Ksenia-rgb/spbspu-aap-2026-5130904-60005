#include <cstddef>
#include <exception>
#include <iostream>

#include "../common/shapes/shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/triangle.hpp"
#include "../common/shapes/polygon.hpp"

namespace novikov
{
  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& pivot, double coefficient);
  void printShapes(const Shape* const* shapes, std::size_t count);
  void deleteShapes(Shape* const* shapes, std::size_t count);
}

void novikov::scaleShapes(Shape* const* shapes, std::size_t count, const point_t& pivot, double coefficient)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t before = shapes[i]->getFrameRect().pos;
    shapes[i]->move(pivot);
    const point_t after = shapes[i]->getFrameRect().pos;

    const double dx = (after.x - before.x) * coefficient;
    const double dy = (after.y - before.y) * coefficient;

    shapes[i]->scale(coefficient);
    shapes[i]->move(-dx, -dy);
  }
}

void novikov::printShapes(const Shape* const* shapes, std::size_t count)
{
  double total_area = 0.0;
  double min_x = 0.0;
  double max_x = 0.0;
  double min_y = 0.0;
  double max_y = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double area = shapes[i]->getArea();

    std::cout << "Shape " << i + 1 << '\n';
    std::cout << "Area: " << area << '\n';
    std::cout << "Frame: " << frame.width << " x " << frame.height << '\n';

    total_area += area;

    const double half = 0.5;
    const double left = frame.pos.x - frame.width * half;
    const double right = frame.pos.x + frame.width * half;
    const double bottom = frame.pos.y - frame.height * half;
    const double top = frame.pos.y + frame.height * half;

    if (i == 0)
    {
      min_x = left;
      max_x = right;
      min_y = bottom;
      max_y = top;
    }
    else
    {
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
  }

  std::cout << "Total area: " << total_area << '\n';
  std::cout << "Overall frame: " << max_x - min_x << " x " << max_y - min_y << '\n';
}

void novikov::deleteShapes(Shape* const* shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
}

int main()
{
  const std::size_t count = 3;
  novikov::Shape** const shapes = new novikov::Shape*[count]{};

  try
  {
    const double rectangle_width = 10.0;
    const double rectangle_height = 5.0;
    const novikov::point_t rectangle_center = {2.0, 3.0};
    shapes[0] = new novikov::Rectangle(rectangle_width, rectangle_height, rectangle_center);

    const novikov::point_t triangle_a = {0.0, 0.0};
    const novikov::point_t triangle_b = {4.0, 0.0};
    const novikov::point_t triangle_c = {2.0, 5.0};
    shapes[1] = new novikov::Triangle(triangle_a, triangle_b, triangle_c);

    const std::size_t vertex_count = 5;
    const novikov::point_t vertices[vertex_count] = {
      {0.0, 0.0},
      {4.0, 0.0},
      {5.0, 3.0},
      {2.0, 5.0},
      {-1.0, 3.0},
    };
    shapes[2] = new novikov::Polygon(vertices, vertex_count);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    novikov::deleteShapes(shapes, count);
    delete[] shapes;
    return 1;
  }

  std::cout << "Before scaling:\n";
  novikov::printShapes(shapes, count);

  novikov::point_t pivot = {0.0, 0.0};
  double coefficient = 0.0;

  std::cout << "\nEnter scaling point x and y, then coefficient:\n";
  if (!(std::cin >> pivot.x >> pivot.y >> coefficient) || (coefficient <= 0.0))
  {
    std::cerr << "Invalid scaling parameters\n";
    novikov::deleteShapes(shapes, count);
    delete[] shapes;
    return 1;
  }

  try
  {
    novikov::scaleShapes(shapes, count, pivot, coefficient);
    std::cout << "\nAfter scaling:\n";
    novikov::printShapes(shapes, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    novikov::deleteShapes(shapes, count);
    delete[] shapes;
    return 1;
  }

  novikov::deleteShapes(shapes, count);
  delete[] shapes;
  return 0;
}
