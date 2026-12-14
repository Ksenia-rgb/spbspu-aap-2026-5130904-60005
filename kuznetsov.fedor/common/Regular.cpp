#include <stdexcept>
#include <shapes/Regular.hpp>
#include <cmath>
#include <numbers>
#include <limits>
Regular::Regular(const size_t& k_corner, point_t pos, double len_side):
  k_corner_(k_corner),
  pos_(pos),
  len_side_(len_side)
{
  if (k_corner <= 0 || len_side_ <= 0)
  {
    throw std::invalid_argument("invalid arg in Regular construct\n");
  }
}

double Regular::getArea() const
{
  double res = ((k_corner_ * len_side_ * len_side_) / 4 * (std::tan(std::numbers::pi / k_corner_)));
  return res;
}

rectangle_t Regular::getFrameRect() const
{
  double x_max = std::numeric_limits< double >::lowest(), x_min = std::numeric_limits< double >::max();
  double y_max = std::numeric_limits< double >::lowest(), y_min = std::numeric_limits< double >::max();

  double Rad = len_side_ / (2 * std::sin(std::numbers::pi / k_corner_));

  for (size_t i = 0; i < k_corner_; i++)
  {
    double x_now = 0, y_now = 0;

    x_now = pos_.x + Rad * std::cos((2 * std::numbers::pi * i) / k_corner_);
    y_now = pos_.y + Rad * std::sin((2 * std::numbers::pi * i) / k_corner_);

    if (x_now > x_max)
    {
      x_max = x_now;
    }
    if (x_now < x_min)
    {
      x_min = x_now;
    }
    if (y_now > y_max)
    {
      y_max = y_now;
    }
    if (y_now < y_min)
    {
      y_min = y_now;
    }
  }

  double wid = x_max - x_min;
  double h = y_max - y_min;

  rectangle_t res = {wid, h, {(x_min + x_max) / 2, (y_min + y_max) / 2}};

  return res;
}

void Regular::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("invalid arg in scale regular");
  }

  const point_t frame_cent = getFrameRect().pos;
  pos_.x = frame_cent.x + (pos_.x - frame_cent.x) * k;
  pos_.y = frame_cent.y + (pos_.y - frame_cent.y) * k;
  len_side_ *= k;
}

void Regular::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

