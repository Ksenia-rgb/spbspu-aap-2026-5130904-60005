#include <shapes/bubble.hpp>

#include <stdexcept>

namespace {
  const double pi = 3.14159265358979323846;
}

namespace abdullaeva {
  Bubble::Bubble(point_t circle_center, double radius, point_t pos):
    circle_center_(circle_center),
    radius_(radius),
    pos_(pos)
  {
    if (!(radius > 0.0)) {
      throw std::invalid_argument("bubble radius must be positive");
    }
    const double dx = pos.x - circle_center.x;
    const double dy = pos.y - circle_center.y;
    const double distance_squared = dx * dx + dy * dy;
    if (!(distance_squared > 0.0 && distance_squared < radius * radius)) {
      throw std::invalid_argument("bubble point must be inside the circle and differ from its center");
    }
  }

  double Bubble::getArea() const
  {
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    const double diameter = 2.0 * radius_;
    return {diameter, diameter, circle_center_};
  }

  void Bubble::move(point_t destination)
  {
    move(destination.x - pos_.x, destination.y - pos_.y);
  }

  void Bubble::move(double dx, double dy)
  {
    circle_center_.x += dx;
    circle_center_.y += dy;
    pos_.x += dx;
    pos_.y += dy;
  }

  void Bubble::scale(double factor)
  {
    if (!(factor > 0.0)) {
      throw std::invalid_argument("scale factor must be positive");
    }
    circle_center_.x = pos_.x + (circle_center_.x - pos_.x) * factor;
    circle_center_.y = pos_.y + (circle_center_.y - pos_.y) * factor;
    radius_ *= factor;
  }

  Shape *Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
