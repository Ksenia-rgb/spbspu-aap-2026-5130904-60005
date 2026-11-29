#include "regular.hpp"
#include <stdexcept>
#include <cmath>
#include <algorithm>

namespace usmanov
{
  Regular::Regular(std::size_t vertices, double radius, const point_t &center):
    vertices_(vertices),
    radius_(radius),
    center_(center)
  {
    if (vertices < 3 || radius <= 0.0)
    {
      throw std::invalid_argument("Invalid regular polygon parameters");
    }
  }

  double Regular::getArea() const
  {
    const double pi = std::acos(-1.0);
    const double n = static_cast< double >(vertices_);
    return 0.5 * n * radius_ * radius_ * std::sin((2.0 * pi) / n);
  }

  rectangle_t Regular::getFrameRect() const
  {
    const double pi = std::acos(-1.0);
    const double step = (2.0 * pi) / static_cast< double >(vertices_);
    const double start_angle = pi / 2.0;

    double min_x = center_.x + radius_ * std::cos(start_angle);
    double max_x = min_x;
    double min_y = center_.y + radius_ * std::sin(start_angle);
    double max_y = min_y;

    for (std::size_t i = 1; i < vertices_; ++i)
    {
      const double angle = start_angle + static_cast< double >(i) * step;
      const double vx = center_.x + radius_ * std::cos(angle);
      const double vy = center_.y + radius_ * std::sin(angle);
      min_x = std::min(min_x, vx);
      max_x = std::max(max_x, vx);
      min_y = std::min(min_y, vy);
      max_y = std::max(max_y, vy);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t frame_center = {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0};
    return {width, height, frame_center};
  }

  void Regular::move(const point_t &pos)
  {
    center_ = pos;
  }

  void Regular::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Regular::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    radius_ *= k;
  }
}

