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
  double totalArea = 0.0;
  double minX = 0.0;
  double maxX = 0.0;
  double minY = 0.0;
  double maxY = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double area = shapes[i]->getArea();

    std::cout << "Shape " << i + 1 << '\n';
    std::cout << "Area: " << area << '\n';
    std::cout << "Frame: " << frame.width << " x " << frame.height << '\n';

    totalArea += area;

    const double left = frame.pos.x - frame.width / 2.0;
    const double right = frame.pos.x + frame.width / 2.0;
    const double bottom = frame.pos.y - frame.height / 2.0;
    const double top = frame.pos.y + frame.height / 2.0;

    if (i == 0)
    {
      minX = left;
      maxX = right;
      minY = bottom;
      maxY = top;
    }
    else
    {
      if (left < minX)
      {
        minX = left;
      }
      if (right > maxX)
      {
        maxX = right;
      }
      if (bottom < minY)
      {
        minY = bottom;
      }
      if (top > maxY)
      {
        maxY = top;
      }
    }
  }

  std::cout << "Total area: " << totalArea << '\n';
  std::cout << "Overall frame: " << maxX - minX << " x " << maxY - minY << '\n';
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
  novikov::Shape** shapes = new novikov::Shape*[count]{};

  try
  {
    shapes[0] = new novikov::Rectangle(10.0, 5.0, { 2.0, 3.0 });
    shapes[1] = new novikov::Triangle({ 0.0, 0.0 }, { 4.0, 0.0 }, { 2.0, 5.0 });

    const std::size_t vertexCount = 5;
    const novikov::point_t vertices[vertexCount] = {
      { 0.0, 0.0 },
      { 4.0, 0.0 },
      { 5.0, 3.0 },
      { 2.0, 5.0 },
      { -1.0, 3.0 },
    };
    shapes[2] = new novikov::Polygon(vertices, vertexCount);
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

  novikov::point_t pivot = { 0.0, 0.0 };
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
