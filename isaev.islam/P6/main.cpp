#include <cstddef>
#include <stdexcept>
#include <iostream>
#include <cmath>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/square.hpp"
#include "../common/shapes/polygon.hpp"
#include "../common/shapes/composite-shape.hpp"

namespace isaev
{
  const int bad_ec = 1;
  const int good_ec = 0;

  const double max_value_v = 1e6;

  const point_t square_center_p{5.0, 5.0};
  const double square_side_v = 3.0;

  const point_t polygon_vertices_a[] = {
    {1.0, 1.0},
    {5.0, 1.0},
    {6.0, 4.0},
    {3.0, 6.0},
    {0.0, 4.0}
  };

  const std::size_t polygon_vertices_count_v = 5;
  const std::size_t triangle_vertices_count_v = 3;

  std::ostream& operator<<(std::ostream& out, const rectangle_t& rect);

  void readParams(std::istream& input, double& x, double& y, double& scale_coef);
  void checkScaleParams(const point_t& anchor, double scale_coef);
  void scaleAbout(Shape& shape, const point_t& anchor, double scale_coef);
  void displayShapesSpecs(
    std::ostream& out,
    const char* title,
    const CompositeShape& shapes);

  int process(std::istream& input, std::ostream& out, std::ostream& err_out);
}

int main()
{
  return isaev::process(std::cin, std::cout, std::cerr);
}

std::ostream& isaev::operator<<(std::ostream& out, const rectangle_t& rect)
{
  out << "width = " << rect.width << ", height = " << rect.height;
  return out << ", center = (" << rect.pos.x << ", " << rect.pos.y << ")";
}

void isaev::readParams(
  std::istream& input,
  double& x,
  double& y,
  double& scale_coef)
{
  if (!(input >> x >> y >> scale_coef))
  {
    throw std::runtime_error("Invalid input");
  }

  int ch = input.peek();

  while (ch == ' ' || ch == '\t' || ch == '\r')
  {
    input.get();
    ch = input.peek();
  }

  if (ch != '\n' && ch != std::char_traits<char>::eof())
  {
    throw std::invalid_argument(
      "Exactly 3 parameters required: x, y and multiplier");
  }

  if (ch == '\n')
  {
    input.get();
  }

  if (!std::isfinite(x) ||
      !std::isfinite(y) ||
      !std::isfinite(scale_coef))
  {
    throw std::invalid_argument("Parameters must be finite");
  }
}

void isaev::checkScaleParams(const point_t& anchor, double scale_coef)
{
  if (!(scale_coef > 0.0))
  {
    throw std::invalid_argument("Scale factor must be positive only");
  }

  if (std::abs(anchor.x) > max_value_v ||
      std::abs(anchor.y) > max_value_v ||
      scale_coef > max_value_v)
  {
    throw std::invalid_argument(
      "Values must satisfy |x|, |y| <= 1e6 and scale factor <= 1e6");
  }
}

void isaev::scaleAbout(
  Shape& shape,
  const point_t& anchor,
  double scale_coef)
{
  const point_t before = shape.getFrameRect().pos;

  shape.move(anchor);

  const point_t after = shape.getFrameRect().pos;

  shape.scale(scale_coef);

  shape.move(
    (before.x - after.x) * scale_coef,
    (before.y - after.y) * scale_coef);
}

void isaev::displayShapesSpecs(
  std::ostream& out,
  const char* title,
  const CompositeShape& shapes)
{
  if (shapes.empty())
  {
    throw std::invalid_argument("Empty composite Shape");
  }

  out << "=== " << title << " ===\n";

  for (std::size_t i = 0; i < shapes.size(); ++i)
  {
    out << "Shape " << i + 1 << ":\n";
    out << "  area = " << shapes.at(i).getArea() << "\n";
    out << "  frame: " << shapes.at(i).getFrameRect() << "\n";
  }

  out << "Total area = " << shapes.getArea() << "\n";
  out << "Total frame: " << shapes.getFrameRect() << "\n";
}

int isaev::process(
  std::istream& input,
  std::ostream& out,
  std::ostream& err_out)
{
  try
  {
    CompositeShape composite;

    composite.append(Square(square_center_p, square_side_v));

    composite.append(
      Polygon(polygon_vertices_a, polygon_vertices_count_v));

    composite.append(
      Polygon(polygon_vertices_a, triangle_vertices_count_v));

    CompositeShape composite_copy(composite);

    CompositeShape work(static_cast<CompositeShape&&>(composite_copy));

    out << "Input x, y and scale multiplier (exactly 3 parameters):\n";

    double x = 0.0;
    double y = 0.0;
    double scale_coef = 0.0;

    readParams(input, x, y, scale_coef);

    const point_t anchor_p{x, y};

    checkScaleParams(anchor_p, scale_coef);

    displayShapesSpecs(out, "Before scaling", work);

    scaleAbout(work, anchor_p, scale_coef);

    displayShapesSpecs(out, "After scaling", work);
  }
  catch (const std::invalid_argument& e)
  {
    err_out << "Invalid argument: " << e.what() << '\n';
    return bad_ec;
  }
  catch (const std::runtime_error& e)
  {
    err_out << "Runtime error: " << e.what() << '\n';
    return bad_ec;
  }
  catch (const std::exception& e)
  {
    err_out << "Error: " << e.what() << '\n';
    return bad_ec;
  }

  return good_ec;
}
