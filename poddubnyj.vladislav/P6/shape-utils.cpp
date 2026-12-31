#include "shape-utils.hpp"
#include <stdexcept>

double poddubnyj::getTotalArea(const CompositeShape &shapes)
{
  double total = 0.0;
  for (std::size_t i = 0; i < shapes.size(); ++i) {
    total += shapes.get(i).getArea();
  }
  return total;
}

poddubnyj::rectangle_t poddubnyj::getTotalFrameRect(const CompositeShape &shapes)
{
  if (shapes.empty()) {
    return {0.0, 0.0, {0.0, 0.0}};
  }

  const double half = 0.5;
  const rectangle_t first = shapes.first().getFrameRect();
  double min_x = first.pos.x - first.width * half;
  double max_x = first.pos.x + first.width * half;
  double min_y = first.pos.y - first.height * half;
  double max_y = first.pos.y + first.height * half;

  for (std::size_t i = 1; i < shapes.size(); ++i) {
    const rectangle_t frame = shapes.get(i).getFrameRect();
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

void poddubnyj::scaleShapes(CompositeShape &shapes, const point_t &center, double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }

  for (std::size_t i = 0; i < shapes.size(); ++i) {
    Shape &shape = shapes.get(i);
    const point_t old_pos = shape.getFrameRect().pos;
    shape.move(center);
    const double dx = (old_pos.x - center.x) * k;
    const double dy = (old_pos.y - center.y) * k;
    shape.scale(k);
    shape.move(dx, dy);
  }
}

void poddubnyj::printShapesInfo(std::ostream &out, const CompositeShape &shapes)
{
  for (std::size_t i = 0; i < shapes.size(); ++i) {
    const Shape &shape = shapes.get(i);
    const rectangle_t frame = shape.getFrameRect();
    out << "Shape " << i + 1 << ": area = " << shape.getArea() << ", frame = (" << frame.width << ", " << frame.height
        << ") at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  const rectangle_t total_frame = getTotalFrameRect(shapes);
  out << "Total area = " << getTotalArea(shapes) << "\n";
  out << "Total frame = (" << total_frame.width << ", " << total_frame.height << ") at (" << total_frame.pos.x << ", "
      << total_frame.pos.y << ")\n";
}
