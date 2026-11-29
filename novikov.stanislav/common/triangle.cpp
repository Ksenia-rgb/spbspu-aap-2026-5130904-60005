#include "shapes/triangle.hpp"

#include <cmath>
#include <stdexcept>

novikov::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  a_(a),
  b_(b),
  c_(c)
{
  if (getArea() == 0.0)
  {
    throw std::invalid_argument("Invalid Area");
  }
}

double novikov::Triangle::getArea() const
{
  const double determinant = (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  return std::abs(determinant) / 2.0;
}

novikov::point_t novikov::Triangle::getCenter() const
{
  return { (a_.x + b_.x + c_.x) / 3.0, (a_.y + b_.y + c_.y) / 3.0 };
}

novikov::rectangle_t novikov::Triangle::getFrameRect() const
{
  double minX = a_.x;
  double maxX = a_.x;
  double minY = a_.y;
  double maxY = a_.y;

  if (b_.x < minX)
  {
    minX = b_.x;
  }
  if (c_.x < minX)
  {
    minX = c_.x;
  }
  if (b_.x > maxX)
  {
    maxX = b_.x;
  }
  if (c_.x > maxX)
  {
    maxX = c_.x;
  }
  if (b_.y < minY)
  {
    minY = b_.y;
  }
  if (c_.y < minY)
  {
    minY = c_.y;
  }
  if (b_.y > maxY)
  {
    maxY = b_.y;
  }
  if (c_.y > maxY)
  {
    maxY = c_.y;
  }

  const point_t center = { (maxX + minX) / 2.0, (maxY + minY) / 2.0 };
  return { maxX - minX, maxY - minY, center };
}

void novikov::Triangle::move(const point_t& point)
{
  const point_t center = getCenter();
  move(point.x - center.x, point.y - center.y);
}

void novikov::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;

  b_.x += dx;
  b_.y += dy;

  c_.x += dx;
  c_.y += dy;
}

void novikov::Triangle::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid coefficient");
  }

  const point_t center = getCenter();

  a_.x = center.x + (a_.x - center.x) * coefficient;
  a_.y = center.y + (a_.y - center.y) * coefficient;

  b_.x = center.x + (b_.x - center.x) * coefficient;
  b_.y = center.y + (b_.y - center.y) * coefficient;

  c_.x = center.x + (c_.x - center.x) * coefficient;
  c_.y = center.y + (c_.y - center.y) * coefficient;
}
