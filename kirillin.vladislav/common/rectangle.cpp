#include "./shapes/rectangle.hpp"
#include <stdexcept>

namespace kirillin {
Rectangle::Rectangle(point_t pos, double width, double height)
    : pos_(pos), width_(width), height_(height) {
  if (width <= 0 || height <= 0) {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

double Rectangle::getArea() const { return width_ * height_; }

rectangle_t Rectangle::getFrameRect() const { return {width_, height_, pos_}; }

void Rectangle::move(double dx, double dy) {
  pos_.x += dx;
  pos_.y += dy;
}

void Rectangle::move(point_t pos) { pos_ = pos; }

void Rectangle::scale(double k) {
  if (k <= 0)
    throw std::invalid_argument("Scale factor must be positive");
  width_ *= k;
  height_ *= k;
}
Shape *Rectangle::clone() const { return new Rectangle(*this); }
} // namespace kirillin
