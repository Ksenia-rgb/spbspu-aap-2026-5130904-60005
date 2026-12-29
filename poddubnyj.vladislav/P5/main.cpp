#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/rubber.hpp"

namespace poddubnyj {
  double getTotalArea(const Shape *const *shapes, std::size_t count);
  rectangle_t getTotalFrameRect(const Shape *const *shapes, std::size_t count);
  void scaleShapes(Shape *const *shapes, std::size_t count, const point_t &center, double k);
  void printShapesInfo(std::ostream &out, const Shape *const *shapes, std::size_t count);
}

double poddubnyj::getTotalArea(const Shape *const *shapes, std::size_t count)
{
  double total = 0.0;
  for (std::size_t i = 0; i < count; ++i) {
    total += shapes[i]->getArea();
  }
  return total;
}

poddubnyj::rectangle_t poddubnyj::getTotalFrameRect(const Shape *const *shapes, std::size_t count)
{
  if (count == 0) {
    return {0.0, 0.0, {0.0, 0.0}};
  }

  const double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width * half;
  double max_x = first.pos.x + first.width * half;
  double min_y = first.pos.y - first.height * half;
  double max_y = first.pos.y + first.height * half;

  for (std::size_t i = 1; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double cur_min_x = frame.pos.x - frame.width * half;
    const double cur_max_x = frame.pos.x + frame.width * half;
    const double cur_min_y = frame.pos.y - frame.height * half;
    const double cur_max_y = frame.pos.y + frame.height * half;

    if (cur_min_x < min_x) {
      min_x = cur_min_x;
    }
    if (cur_max_x > max_x) {
      max_x = cur_max_x;
    }
    if (cur_min_y < min_y) {
      min_y = cur_min_y;
    }
    if (cur_max_y > max_y) {
      max_y = cur_max_y;
    }
  }

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
}

void poddubnyj::scaleShapes(Shape *const *shapes, std::size_t count, const point_t &center, double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }

  for (std::size_t i = 0; i < count; ++i) {
    const point_t old_pos = shapes[i]->getFrameRect().pos;
    shapes[i]->move(center);
    const double dx = (old_pos.x - center.x) * k;
    const double dy = (old_pos.y - center.y) * k;
    shapes[i]->scale(k);
    shapes[i]->move(dx, dy);
  }
}

void poddubnyj::printShapesInfo(std::ostream &out, const Shape *const *shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    out << "Shape " << i + 1 << ": area = " << shapes[i]->getArea() << ", frame = (" << frame.width << ", "
        << frame.height << ") at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  const rectangle_t total_frame = getTotalFrameRect(shapes, count);
  out << "Total area = " << getTotalArea(shapes, count) << "\n";
  out << "Total frame = (" << total_frame.width << ", " << total_frame.height << ") at (" << total_frame.pos.x << ", "
      << total_frame.pos.y << ")\n";
}

int main()
{
  using namespace poddubnyj;

  try {
    const double rect_w = 4.0;
    const double rect_h = 2.0;
    const point_t rect_pos = {1.0, 1.0};

    const double circle_r = 3.0;
    const point_t circle_pos = {-2.0, 4.0};

    const double inner_r = 1.0;
    const point_t inner_pos = {0.5, 0.5};
    const double outer_r = 4.0;
    const point_t outer_pos = {1.0, 1.0};

    Rectangle rect(rect_w, rect_h, rect_pos);
    Circle circle(circle_r, circle_pos);
    Rubber rubber(inner_r, inner_pos, outer_r, outer_pos);

    const std::size_t count = 3;
    Shape *shapes[count] = {&rect, &circle, &rubber};

    std::cout << "Before scaling:\n";
    printShapesInfo(std::cout, shapes, count);

    point_t scale_center = {0.0, 0.0};
    double k = 0.0;
    if (!(std::cin >> scale_center.x >> scale_center.y >> k) || k <= 0.0) {
      std::cerr << "Error: invalid scaling parameters\n";
      return 1;
    }

    scaleShapes(shapes, count, scale_center, k);

    std::cout << "\nAfter scaling:\n";
    printShapesInfo(std::cout, shapes, count);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
