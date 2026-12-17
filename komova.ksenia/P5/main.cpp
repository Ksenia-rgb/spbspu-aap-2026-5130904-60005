#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/xquare.hpp"
#include "../common/shapes/ring.hpp"

namespace komova
{
  const double two = 2.0;
  const int input_error_code = 1;
  const size_t shapes_count = 4;

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), width = " << frame.width
              << ", height = " << frame.height;
  }

  rectangle_t getTotalFrame(const Shape *const *const shapes, size_t len)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / two;
    double right = first.pos.x + first.width / two;
    double bottom = first.pos.y - first.height / two;
    double top = first.pos.y + first.height / two;
    for (size_t i = 1; i < len; i++)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / two);
      right = std::max(right, frame.pos.x + frame.width / two);
      bottom = std::min(bottom, frame.pos.y - frame.height / two);
      top = std::max(top, frame.pos.y + frame.height / two);
    }
    return {right - left, top - bottom, {(left + right) / two, (bottom + top) / two}};
  }

  void print(const Shape *const *const shapes, size_t len)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < len; i++)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "shape " << i + 1 << ": area = " << area << "; frame: ";
      printFrame(shapes[i]->getFrameRect());
      std::cout << "\n";
    }
    std::cout << "total area = " << total_area << "\n";
    std::cout << "total frame: ";
    printFrame(getTotalFrame(shapes, len));
    std::cout << "\n";
  }

  void scaleAbout(Shape *const *const shapes, size_t len, point_t pt, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (size_t i = 0; i < len; i++)
    {
      Shape *const shape = shapes[i];
      const point_t old = shape->getFrameRect().pos;
      shape->move(pt);
      shape->scale(k);
      shape->move(k * (old.x - pt.x), k * (old.y - pt.y));
    }
  }
}

int main()
{
  const double rect1_xy = 0.0;
  const double rect1_width = 4.0;
  const double rect1_height = 2.0;

  const double rect2_x = -3.0;
  const double rect2_y = 1.0;
  const double rect2_side = 1.5;

  const double xquare_xy = 5.0;
  const double xquare_side = 3.0;

  const double ring_x = 1.0;
  const double ring_y = 7.0;
  const double ring_outer_radius = 2.5;
  const double ring_inner_radius = 2.0;

  try
  {
    komova::Rectangle rect1(komova::point_t{rect1_xy, rect1_xy}, rect1_width, rect1_height);
    komova::Rectangle rect2(komova::point_t{rect2_x, rect2_y}, rect2_side, rect2_side);
    komova::Xquare xq(komova::point_t{xquare_xy, xquare_xy}, xquare_side);
    komova::Ring ring(komova::point_t{ring_x, ring_y}, ring_outer_radius, ring_inner_radius);
    komova::Shape *const shapes[komova::shapes_count] = {&rect1, &rect2, &xq, &ring};
    std::cout << "Before scaling:\n";
    komova::print(shapes, komova::shapes_count);
    komova::point_t pt{};
    double k = 0.0;
    std::cout << "Enter point x y and scale factor k: ";
    if (!(std::cin >> pt.x >> pt.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      return komova::input_error_code;
    }
    komova::scaleAbout(shapes, komova::shapes_count, pt, k);
    std::cout << "After scaling:\n";
    komova::print(shapes, komova::shapes_count);
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return komova::input_error_code;
  }
}

