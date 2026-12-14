#include "shapes/rectangle.hpp"

#include <stdexcept>

denisevich::Rectangle::Rectangle(rectangle_t input):
  data_(input)
{
  if (input.width <= 0.0 || input.height <= 0.0)
  {
    throw std::invalid_argument("rectangle must be real");
  }
}

denisevich::Rectangle::Rectangle(const Rectangle& other):
  data_(other.data_)
{
}

denisevich::Shape* denisevich::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double denisevich::Rectangle::getArea() const
{
  return data_.height * data_.width;
}

denisevich::rectangle_t denisevich::Rectangle::getFrameRect() const
{
  return data_;
}

void denisevich::Rectangle::move(double dx, double dy)
{
  data_.pos.x += dx;
  data_.pos.y += dy;
}

void denisevich::Rectangle::move(point_t p)
{
  data_.pos = p;
}

void denisevich::Rectangle::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Rectangle.scale() : invalid size factor");
  }
  data_.height *= k;
  data_.width *= k;
}
