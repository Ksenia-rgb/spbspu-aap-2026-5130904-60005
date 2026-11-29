#include "shapes/rectangle.hpp"

#include <stdexcept>

denisevich::Rectangle::Rectangle(rectangle_t input):
  data(input)
{
  if (input.width <= 0.0 || input.height <= 0.0) {
    throw std::invalid_argument("rectangle must be real");
  }
}

double denisevich::Rectangle::getArea() const
{
  return data.height * data.width;
}

denisevich::rectangle_t denisevich::Rectangle::getFrameRect() const
{
  return data;
}

void denisevich::Rectangle::move(double dx, double dy)
{
  data.pos.x += dx;
  data.pos.y += dy;
}

void denisevich::Rectangle::move(point_t p)
{
  data.pos = p;
}

void denisevich::Rectangle::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Rectangle.scale() : invalid size factor");
  }
  data.height *= k;
  data.width *= k;
}
