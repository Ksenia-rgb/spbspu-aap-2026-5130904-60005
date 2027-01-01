#include "shape-utils.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

void tanriverdikivanc::checkShapes(const Shape* const* shapes, std::size_t count)
{
  if (shapes == nullptr || count == 0)
  {
    throw std::invalid_argument("empty shape array");
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    if (shapes[i] == nullptr)
    {
      throw std::invalid_argument("null shape pointer");
    }
  }
}

void tanriverdikivanc::checkValue(double value)
{
  if (!std::isfinite(value))
  {
    throw std::overflow_error("floating-point overflow");
  }
}

void tanriverdikivanc::printRect(const rectangle_t& rect)
{
  checkValue(rect.width);
  checkValue(rect.height);
  checkValue(rect.pos.x);
  checkValue(rect.pos.y);
  if (rect.width <= 0.0 || rect.height <= 0.0)
  {
    throw std::underflow_error("shape size is too small");
  }
  std::cout << "center (" << rect.pos.x << ", " << rect.pos.y << "), width " << rect.width << ", height " << rect.height
            << '\n';
}

void tanriverdikivanc::printInfo(const Shape* const* shapes, std::size_t count)
{
  checkShapes(shapes, count);

  double total_area = 0.0;
  double min_x = 0.0;
  double max_x = 0.0;
  double min_y = 0.0;
  double max_y = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    checkValue(area);
    if (area <= 0.0)
    {
      throw std::underflow_error("shape area is too small");
    }
    total_area += area;
    checkValue(total_area);

    const rectangle_t rect = shapes[i]->getFrameRect();
    std::cout << "Shape " << i + 1 << ": area " << area << "\n  frame: ";
    printRect(rect);

    const double left = rect.pos.x - rect.width / 2.0;
    const double right = rect.pos.x + rect.width / 2.0;
    const double bottom = rect.pos.y - rect.height / 2.0;
    const double top = rect.pos.y + rect.height / 2.0;

    min_x = (i == 0) ? left : std::min(min_x, left);
    max_x = (i == 0) ? right : std::max(max_x, right);
    min_y = (i == 0) ? bottom : std::min(min_y, bottom);
    max_y = (i == 0) ? top : std::max(max_y, top);
  }

  std::cout << "Total area: " << total_area << "\nTotal frame: ";
  const point_t center{min_x / 2.0 + max_x / 2.0, min_y / 2.0 + max_y / 2.0};
  printRect({max_x - min_x, max_y - min_y, center});
}

void tanriverdikivanc::scaleAll(Shape* const* shapes, std::size_t count, const point_t& point, double factor)
{
  checkShapes(shapes, count);
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("invalid scale factor");
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t before = shapes[i]->getFrameRect().pos;
    shapes[i]->move(point);
    const point_t after = shapes[i]->getFrameRect().pos;
    shapes[i]->scale(factor);
    shapes[i]->move((before.x - after.x) * factor, (before.y - after.y) * factor);
  }
}
