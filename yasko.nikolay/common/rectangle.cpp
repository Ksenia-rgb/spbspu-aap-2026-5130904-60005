#include "shapes/rectangle.hpp"

#include <stdexcept>

yasko::Rectangle::Rectangle(const point_t &center, double width, double height):
  center_(center),
  width_(width),
  height_(height)
{
  if (width_ <= 0.0 || height_ <= 0.0)
  {
    throw std::invalid_argument("rectangle : sides muse be > 0 ");
  }
}
yasko::Rectangle::Rectangle(const point_t &left_corner, const point_t &right_corner)
{
  if (left_corner.x == right_corner.x || left_corner.y == right_corner.y)
  {
    throw std::invalid_argument("");
  }
  width_ = right_corner.x - left_corner.x;
  height_ = right_corner.y - left_corner.y;
  center_ = {left_corner.x + width_ / 2, left_corner.y + height_ / 2};
}
double yasko::Rectangle::getArea() const
{
  return width_ * height_;
}
yasko::rectangle_t yasko::Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}
void yasko::Rectangle::move(const point_t &p)
{
  center_ = p;
}
void yasko::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}
void yasko::Rectangle::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale : 'k' muse be > 0 ");
  }
  width_ *= k;
  height_ *= k;
}
yasko::Shape *yasko::Rectangle::clone() const
{
  return new Rectangle(*this);
}
