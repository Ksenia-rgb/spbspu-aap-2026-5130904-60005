#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/shapes/base-types.hpp"
#include "../common/shapes/complexquad.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/triangle.hpp"

namespace psareva
{
  const int success_code = 0;
  const int error_code = 1;
  const std::size_t shapes_count = 3;

  const point_t rect_pos = {-2.0, 1.0};
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const point_t tri_a = {0.0, 0.0};
  const point_t tri_b = {3.0, 0.0};
  const point_t tri_c = {0.0, 4.0};
  const point_t quad_a = {2.0, -2.0};
  const point_t quad_b = {6.0, 2.0};
  const point_t quad_c = {6.0, -2.0};
  const point_t quad_d = {2.0, 2.0};

  void scaleShape(Shape& shape, const point_t& anchor, double k);
  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& anchor, double k);
  double calcTotalArea(const Shape* const* shapes, std::size_t count);
  rectangle_t calcTotalFrameRect(const Shape* const* shapes, std::size_t count);
  void printFrameRect(std::ostream& out, const rectangle_t& rect);
  void printShapesInfo(std::ostream& out, const Shape* const* shapes, std::size_t count);
  int run(std::istream& in, std::ostream& out, std::ostream& err);
}

void psareva::scaleShape(Shape& shape, const point_t& anchor, double k)
{
  const point_t prev_pos = shape.getFrameRect().pos;
  shape.move(anchor);
  const point_t new_pos = shape.getFrameRect().pos;
  shape.scale(k);
  shape.move((prev_pos.x - new_pos.x) * k, (prev_pos.y - new_pos.y) * k);
}

void psareva::scaleShapes(Shape* const* shapes, std::size_t count, const point_t& anchor, double k)
{
  if (shapes == nullptr || count == 0)
  {
    throw std::invalid_argument("Empty shapes array");
  }
  if (!std::isfinite(anchor.x) || !std::isfinite(anchor.y) || !std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Invalid scaling parameters");
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    scaleShape(*shapes[i], anchor, k);
  }
}

double psareva::calcTotalArea(const Shape* const* shapes, std::size_t count)
{
  double total = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    total += shapes[i]->getArea();
  }
  return total;
}

psareva::rectangle_t psareva::calcTotalFrameRect(const Shape* const* shapes, std::size_t count)
{
  if (shapes == nullptr || count == 0)
  {
    throw std::invalid_argument("Empty shapes array");
  }
  double min_x = 0.0;
  double max_x = 0.0;
  double min_y = 0.0;
  double max_y = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double left = frame.pos.x - frame.width / 2;
    const double right = frame.pos.x + frame.width / 2;
    const double bottom = frame.pos.y - frame.height / 2;
    const double top = frame.pos.y + frame.height / 2;
    min_x = (i == 0) ? left : std::min(min_x, left);
    max_x = (i == 0) ? right : std::max(max_x, right);
    min_y = (i == 0) ? bottom : std::min(min_y, bottom);
    max_y = (i == 0) ? top : std::max(max_y, top);
  }
  const double width = max_x - min_x;
  const double height = max_y - min_y;
  return {width, height, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void psareva::printFrameRect(std::ostream& out, const rectangle_t& rect)
{
  out << "width = " << rect.width << ", height = " << rect.height;
  out << ", pos = (" << rect.pos.x << ", " << rect.pos.y << ")";
}

void psareva::printShapesInfo(std::ostream& out, const Shape* const* shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    out << "Shape " << (i + 1) << " area = " << shapes[i]->getArea() << ", frame: ";
    printFrameRect(out, shapes[i]->getFrameRect());
    out << "\n";
  }
  out << "Total area = " << calcTotalArea(shapes, count) << "\n";
  out << "Total frame: ";
  printFrameRect(out, calcTotalFrameRect(shapes, count));
  out << "\n";
}

int psareva::run(std::istream& in, std::ostream& out, std::ostream& err)
{
  try
  {
    Rectangle rect(rect_pos, rect_width, rect_height);
    Triangle triangle(tri_a, tri_b, tri_c);
    Complexquad quad(quad_a, quad_b, quad_c, quad_d);

    Shape* const shapes[shapes_count] = {&rect, &triangle, &quad};

    out << "Before scaling:\n";
    printShapesInfo(out, shapes, shapes_count);

    point_t anchor = {0.0, 0.0};
    double k = 0.0;
    if (!(in >> anchor.x >> anchor.y >> k))
    {
      err << "Invalid input\n";
      return error_code;
    }
    if (!std::isfinite(anchor.x) || !std::isfinite(anchor.y) || !std::isfinite(k) || k <= 0.0)
    {
      err << "Invalid scaling parameters\n";
      return error_code;
    }

    scaleShapes(shapes, shapes_count, anchor, k);

    out << "After scaling:\n";
    printShapesInfo(out, shapes, shapes_count);
  }
  catch (const std::exception& e)
  {
    err << e.what() << "\n";
    return error_code;
  }

  return success_code;
}

int main()
{
  return psareva::run(std::cin, std::cout, std::cerr);
}
