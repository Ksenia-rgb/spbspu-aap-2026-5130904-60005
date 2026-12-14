#include <iostream>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/composite-shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/rubber.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/square.hpp"

namespace
{
  const int good_exit_code = 0;
  const int bad_exit_code = 1;

  const double rect_width = 5.0;
  const double rect_height = 10.0;
  const tsulyauf::point_t rect_pos{0.0, 0.0};

  const double sq_side = 1.0;
  const tsulyauf::point_t sq_pos{5.0, 1.0};

  const double rub_ext_r = 5.0;
  const double rub_int_r = 4.0;
  const tsulyauf::point_t rub_ext_pos{0.0, 0.0};
  const tsulyauf::point_t rub_int_pos{0.99, 0.0};

  void appendSafe(tsulyauf::CompositeShape& fig, tsulyauf::Shape* shape)
  {
    try
    {
      fig.append(shape);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }

  void preappendSafe(tsulyauf::CompositeShape& fig, tsulyauf::Shape* shape)
  {
    try
    {
      fig.preappend(shape);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }

  void addSafe(tsulyauf::CompositeShape& fig, tsulyauf::Shape* shape, std::size_t pos)
  {
    try
    {
      fig.add(shape, pos);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }
}

namespace tsulyauf
{
  std::ostream& operator<<(std::ostream& out, point_t pos);
  std::ostream& operator<<(std::ostream& out, rectangle_t rect);
  std::ostream& operator<<(std::ostream& out, const Shape& shape);

  double getArea(const CompositeShape& fig);
  rectangle_t getFrameRect(const CompositeShape& fig);
  void scale(CompositeShape& fig, point_t center, double k);
  void printShapes(std::ostream& out, const CompositeShape& fig);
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

double tsulyauf::getArea(const CompositeShape& fig)
{
  double res = 0.0;
  for (std::size_t i = 0; i < fig.size(); ++i)
  {
    res += fig.get(i).getArea();
  }
  return res;
}

tsulyauf::rectangle_t tsulyauf::getFrameRect(const CompositeShape& fig)
{
  if (fig.empty())
  {
    throw std::invalid_argument("Empty composite figure!");
  }

  const double half = 0.5;
  const rectangle_t first_rect = fig.get(0).getFrameRect();
  double min_x = first_rect.pos.x - first_rect.width * half;
  double max_x = first_rect.pos.x + first_rect.width * half;
  double min_y = first_rect.pos.y - first_rect.height * half;
  double max_y = first_rect.pos.y + first_rect.height * half;

  for (std::size_t i = 1; i < fig.size(); ++i)
  {
    const rectangle_t rect = fig.get(i).getFrameRect();
    const double left = rect.pos.x - rect.width * half;
    const double right = rect.pos.x + rect.width * half;
    const double bottom = rect.pos.y - rect.height * half;
    const double top = rect.pos.y + rect.height * half;

    min_x = (min_x < left) ? min_x : left;
    max_x = (max_x > right) ? max_x : right;
    min_y = (min_y < bottom) ? min_y : bottom;
    max_y = (max_y > top) ? max_y : top;
  }

  return rectangle_t{max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
}

void tsulyauf::scale(CompositeShape& fig, point_t center, double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Wrong scale!");
  }

  for (std::size_t i = 0; i < fig.size(); ++i)
  {
    Shape& shape = fig.get(i);
    const point_t before = shape.getFrameRect().pos;
    shape.move(center);
    const point_t after = shape.getFrameRect().pos;

    const double dx = after.x - before.x;
    const double dy = after.y - before.y;

    shape.scale(k);
    shape.move(-dx * k, -dy * k);
  }
}

void tsulyauf::printShapes(std::ostream& out, const CompositeShape& fig)
{
  for (std::size_t i = 0; i < fig.size(); ++i)
  {
    out << fig.get(i);
  }
  out << "Total area: " << getArea(fig) << '\n' << "Combined frame: " << getFrameRect(fig) << '\n';
}

int tsulyauf::process(std::istream& in, std::ostream& out, std::ostream& err)
{
  try
  {
    CompositeShape fig;
    appendSafe(fig, new Rectangle(rect_width, rect_height, rect_pos));
    preappendSafe(fig, new Square(sq_side, sq_pos));
    addSafe(fig, new Rubber(rub_ext_r, rub_int_r, rub_ext_pos, rub_int_pos), 1);

    out << "Before scale:\n";
    printShapes(out, fig);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(in >> x >> y >> k))
    {
      throw std::runtime_error("Invalid scale parameters input!");
    }

    scale(fig, {x, y}, k);

    out << "\nAfter scale:\n";
    printShapes(out, fig);
  }
  catch (const std::exception& e)
  {
    err << e.what() << '\n';
    return bad_exit_code;
  }

  return good_exit_code;
}
