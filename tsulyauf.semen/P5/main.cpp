#include <cstddef>
#include <exception>
#include <iostream>
#include <ostream>
#include <stdexcept>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/rubber.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/square.hpp"

namespace
{

  const int good_exit_code = 0;
  const int bad_exit_code = 1;
  const std::size_t shapes_count = 3;

  const double rect_width = 5.0;
  const double rect_height = 10.0;
  const tsulyauf::point_t rect_pos{0.0, 0.0};

  const double sq_side = 1.0;
  const tsulyauf::point_t sq_pos{5.0, 1.0};

  const double rub_ext_r = 5.0;
  const double rub_int_r = 4.0;
  const tsulyauf::point_t rub_ext_pos{0.0, 0.0};
  const tsulyauf::point_t rub_int_pos{0.99, 0.0};
}

namespace tsulyauf
{

  std::ostream& operator<<(std::ostream& out, point_t pos);
  std::ostream& operator<<(std::ostream& out, rectangle_t rect);
  std::ostream& operator<<(std::ostream& out, const Shape& shape);

  double getArea(const Shape* const* arr, std::size_t size);
  rectangle_t getFrameRect(const Shape* const* arr, std::size_t size);
  void scale(Shape* const* arr, std::size_t size, point_t center, double k);
  void printShapes(std::ostream& out, const Shape* const* arr, std::size_t size);
  int process(std::istream& in, std::ostream& out, std::ostream& err);
}

int main()
{
  return tsulyauf::process(std::cin, std::cout, std::cerr);
}

std::ostream& tsulyauf::operator<<(std::ostream& out, point_t pos)
{
  return out << "{ x: " << pos.x << ", y: " << pos.y << " }";
}

std::ostream& tsulyauf::operator<<(std::ostream& out, rectangle_t rect)
{
  return out << "{ height: " << rect.height << ", width: " << rect.width << ", pos: " << rect.pos << " }";
}

std::ostream& tsulyauf::operator<<(std::ostream& out, const Shape& shape)
{
  return out << "Area: " << shape.getArea() << "\nFrame rectangle: " << shape.getFrameRect() << '\n';
}

double tsulyauf::getArea(const Shape* const* arr, std::size_t size)
{
  if (!arr)
  {
    throw std::invalid_argument("Zero pointer array!");
  }

  double res = 0.0;
  for (std::size_t i = 0; i < size; ++i)
  {
    if (arr[i])
    {
      res += arr[i]->getArea();
    }
  }
  return res;
}

tsulyauf::rectangle_t tsulyauf::getFrameRect(const Shape* const* arr, std::size_t size)
{
  if (!arr)
  {
    throw std::invalid_argument("Zero pointer array!");
  }

  const double half = 0.5;
  double min_x = 0.0;
  double max_x = 0.0;
  double min_y = 0.0;
  double max_y = 0.0;
  bool has_shapes = false;

  for (std::size_t i = 0; i < size; ++i)
  {
    if (!arr[i])
    {
      continue;
    }

    const rectangle_t rect = arr[i]->getFrameRect();
    const double left = rect.pos.x - rect.width * half;
    const double right = rect.pos.x + rect.width * half;
    const double bottom = rect.pos.y - rect.height * half;
    const double top = rect.pos.y + rect.height * half;

    if (!has_shapes)
    {
      min_x = left;
      max_x = right;
      min_y = bottom;
      max_y = top;
      has_shapes = true;
    }
    else
    {
      min_x = (min_x < left) ? min_x : left;
      max_x = (max_x > right) ? max_x : right;
      min_y = (min_y < bottom) ? min_y : bottom;
      max_y = (max_y > top) ? max_y : top;
    }
  }

  if (!has_shapes)
  {
    throw std::invalid_argument("Zero pointer array!");
  }

  return rectangle_t{max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
}

void tsulyauf::scale(Shape* const* arr, std::size_t size, point_t center, double k)
{
  if (!arr)
  {
    throw std::invalid_argument("Zero pointer array!");
  }
  if (k <= 0.0)
  {
    throw std::invalid_argument("Wrong scale!");
  }

  for (std::size_t i = 0; i < size; ++i)
  {
    if (arr[i])
    {
      const point_t before = arr[i]->getFrameRect().pos;
      arr[i]->move(center);
      const point_t after = arr[i]->getFrameRect().pos;

      const double dx = after.x - before.x;
      const double dy = after.y - before.y;

      arr[i]->scale(k);
      arr[i]->move(-dx * k, -dy * k);
    }
  }
}

void tsulyauf::printShapes(std::ostream& out, const Shape* const* arr, std::size_t size)
{
  for (std::size_t i = 0; i < size; ++i)
  {
    if (arr[i])
    {
      out << *arr[i];
    }
  }
  out << "Total area: " << getArea(arr, size) << '\n' << "Combined frame: " << getFrameRect(arr, size) << '\n';
}

int tsulyauf::process(std::istream& in, std::ostream& out, std::ostream& err)
{
  try
  {
    Rectangle rect(rect_width, rect_height, rect_pos);
    Square sq(sq_side, sq_pos);
    Rubber rub(rub_ext_r, rub_int_r, rub_ext_pos, rub_int_pos);

    Shape* arr[shapes_count]{&rect, &sq, &rub};

    out << "Before scale:\n";
    printShapes(out, arr, shapes_count);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(in >> x >> y >> k))
    {
      throw std::runtime_error("Invalid scale parameters input!");
    }

    scale(arr, shapes_count, {x, y}, k);

    out << "\nAfter scale:\n";
    printShapes(out, arr, shapes_count);
  }
  catch (const std::exception& e)
  {
    err << e.what() << '\n';
    return bad_exit_code;
  }

  return good_exit_code;
}
