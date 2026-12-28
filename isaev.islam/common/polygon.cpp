#include "shapes/polygon.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  using isaev::point_t;

  constexpr double epsilon = 1e-12;
  constexpr double centroid_coef = 6.0;
  constexpr double digit = 2.0;

  double getSignedArea(const point_t* vertices, std::size_t count)
  {
    const point_t& origin = vertices[0];
    double sum = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t& a = vertices[i];
      const point_t& b = vertices[(i + 1) % count];

      sum += (a.x - origin.x) * (b.y - origin.y) - (b.x - origin.x) * (a.y - origin.y);
    }

    return sum / digit;
  }

  point_t getCenter(const point_t* vertices, std::size_t count)
  {
    const point_t& origin = vertices[0];
    const double area = getSignedArea(vertices, count);

    double cx = 0.0;
    double cy = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t& a = vertices[i];
      const point_t& b = vertices[(i + 1) % count];

      const double ax = a.x - origin.x;
      const double ay = a.y - origin.y;
      const double bx = b.x - origin.x;
      const double by = b.y - origin.y;

      const double cross = ax * by - bx * ay;

      cx += (ax + bx) * cross;
      cy += (ay + by) * cross;
    }

    const double k = centroid_coef * area;

    return {origin.x + cx / k, origin.y + cy / k};
  }

  void validate(const point_t* vertices, std::size_t count)
  {
    if (vertices == nullptr || count < 3)
    {
      throw std::invalid_argument("Polygon: at least 3 vertices are required");
    }

    for (std::size_t i = 0; i < count; ++i)
    {
      if (!std::isfinite(vertices[i].x) || !std::isfinite(vertices[i].y))
      {
        throw std::invalid_argument("Polygon: invalid or overflowing coordinates");
      }
    }

    const double area = getSignedArea(vertices, count);

    if (!std::isfinite(area) || area == 0.0 || std::abs(area) < epsilon)
    {
      throw std::invalid_argument("Polygon: invalid or overflowing area");
    }

    const point_t center = getCenter(vertices, count);

    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Polygon: invalid or overflowing center");
    }
  }
}

isaev::Polygon::Polygon(const point_t* vertices, std::size_t count):
  vertices_(nullptr),
  count_(0)
{
  validate(vertices, count);

  point_t* const copy = new point_t[count];

  for (std::size_t i = 0; i < count; ++i)
  {
    copy[i] = vertices[i];
  }

  vertices_ = copy;
  count_ = count;
}

isaev::Polygon::Polygon(const Polygon& other):
  vertices_(nullptr),
  count_(other.count_)
{
  if (count_ == 0)
  {
    return;
  }

  vertices_ = new point_t[count_];

  for (std::size_t i = 0; i < count_; ++i)
  {
    vertices_[i] = other.vertices_[i];
  }
}

isaev::Polygon& isaev::Polygon::operator=(const Polygon& other)
{
  if (this != &other)
  {
    point_t* copy = nullptr;

    if (other.count_ != 0)
    {
      copy = new point_t[other.count_];

      for (std::size_t i = 0; i < other.count_; ++i)
      {
        copy[i] = other.vertices_[i];
      }
    }

    delete[] vertices_;
    vertices_ = copy;
    count_ = other.count_;
  }

  return *this;
}

isaev::Polygon::~Polygon()
{
  delete[] vertices_;
}

double isaev::Polygon::getArea() const
{
  return std::abs(getSignedArea(vertices_, count_));
}

isaev::rectangle_t isaev::Polygon::getFrameRect() const
{
  double min_x = vertices_[0].x;
  double max_x = vertices_[0].x;
  double min_y = vertices_[0].y;
  double max_y = vertices_[0].y;

  for (std::size_t i = 1; i < count_; ++i)
  {
    if (vertices_[i].x < min_x)
    {
      min_x = vertices_[i].x;
    }
    if (vertices_[i].x > max_x)
    {
      max_x = vertices_[i].x;
    }
    if (vertices_[i].y < min_y)
    {
      min_y = vertices_[i].y;
    }
    if (vertices_[i].y > max_y)
    {
      max_y = vertices_[i].y;
    }
  }

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / digit, (min_y + max_y) / digit}};
}

void isaev::Polygon::move(const point_t& p)
{
  const point_t center = getCenter(vertices_, count_);
  move(p.x - center.x, p.y - center.y);
}

void isaev::Polygon::move(double dx, double dy)
{
  point_t* const copy = new point_t[count_];

  for (std::size_t i = 0; i < count_; ++i)
  {
    copy[i].x = vertices_[i].x + dx;
    copy[i].y = vertices_[i].y + dy;
  }

  try
  {
    validate(copy, count_);
  }
  catch (...)
  {
    delete[] copy;
    throw;
  }

  delete[] vertices_;
  vertices_ = copy;
}

void isaev::Polygon::scale(double k)
{
  if (!(k > 0.0) || !std::isfinite(k))
  {
    throw std::invalid_argument("Polygon: scale factor must be positive and finite");
  }

  const point_t center = getCenter(vertices_, count_);
  point_t* const copy = new point_t[count_];

  for (std::size_t i = 0; i < count_; ++i)
  {
    copy[i].x = center.x + (vertices_[i].x - center.x) * k;
    copy[i].y = center.y + (vertices_[i].y - center.y) * k;
  }

  try
  {
    validate(copy, count_);
  }
  catch (...)
  {
    delete[] copy;
    throw;
  }

  delete[] vertices_;
  vertices_ = copy;
}

isaev::Shape* isaev::Polygon::clone() const
{
  return new Polygon(*this);
}
