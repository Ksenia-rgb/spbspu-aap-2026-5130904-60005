#include "shapes/polygon.hpp"

#include <cmath>
#include <memory>
#include <stdexcept>

novikov::Polygon::Polygon(const Polygon& other):
  vertices_(new point_t[other.count_]),
  count_(other.count_)
{
  for (std::size_t i = 0; i < count_; ++i)
  {
    vertices_[i] = other.vertices_[i];
  }
}

novikov::Polygon::Polygon(const point_t* vertices, std::size_t count):
  vertices_(nullptr),
  count_(count)
{
  const std::size_t min_vertex_count = 3;
  if ((vertices == nullptr) || (count_ < min_vertex_count))
  {
    throw std::invalid_argument("Invalid polygon parameters");
  }

  vertices_ = new point_t[count_];
  for (std::size_t i = 0; i < count_; ++i)
  {
    vertices_[i] = vertices[i];
  }

  if (getTwiceArea() == 0.0)
  {
    delete[] vertices_;
    vertices_ = nullptr;
    throw std::invalid_argument("Polygon area cannot be zero");
  }
}

novikov::Polygon::~Polygon()
{
  delete[] vertices_;
}

novikov::Polygon& novikov::Polygon::operator=(const Polygon& other)
{
  if (this == &other)
  {
    return *this;
  }

  point_t* const new_vertices = new point_t[other.count_];
  for (std::size_t i = 0; i < other.count_; ++i)
  {
    new_vertices[i] = other.vertices_[i];
  }

  delete[] vertices_;
  vertices_ = new_vertices;
  count_ = other.count_;
  return *this;
}

double novikov::Polygon::getTwiceArea() const
{
  double sum = 0.0;

  for (std::size_t i = 0; i < count_; ++i)
  {
    const std::size_t next = (i + 1) % count_;
    sum += vertices_[i].x * vertices_[next].y - vertices_[next].x * vertices_[i].y;
  }
  return sum;
}

double novikov::Polygon::getArea() const
{
  const double half = 0.5;
  return std::abs(getTwiceArea()) * half;
}

novikov::point_t novikov::Polygon::getCenter() const
{
  const double twice_area = getTwiceArea();
  if (twice_area == 0.0)
  {
    throw std::invalid_argument("Polygon area cannot be zero");
  }

  double center_x = 0.0;
  double center_y = 0.0;

  for (std::size_t i = 0; i < count_; ++i)
  {
    const std::size_t next = (i + 1) % count_;
    const double determinant = vertices_[i].x * vertices_[next].y - vertices_[next].x * vertices_[i].y;
    center_x += (vertices_[i].x + vertices_[next].x) * determinant;
    center_y += (vertices_[i].y + vertices_[next].y) * determinant;
  }
  const double centroid_factor = 3.0;
  const double divisor = centroid_factor * twice_area;
  return {center_x / divisor, center_y / divisor};
}

novikov::rectangle_t novikov::Polygon::getFrameRect() const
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

  const double half = 0.5;
  const point_t center = {(min_x + max_x) * half, (min_y + max_y) * half};
  return {max_x - min_x, max_y - min_y, center};
}

void novikov::Polygon::move(const point_t& point)
{
  const point_t center = getCenter();
  move(point.x - center.x, point.y - center.y);
}

void novikov::Polygon::move(double dx, double dy)
{
  for (std::size_t i = 0; i < count_; ++i)
  {
    vertices_[i].x += dx;
    vertices_[i].y += dy;
  }
}

void novikov::Polygon::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }

  const point_t center = getCenter();

  for (std::size_t i = 0; i < count_; ++i)
  {
    vertices_[i].x = center.x + coefficient * (vertices_[i].x - center.x);
    vertices_[i].y = center.y + coefficient * (vertices_[i].y - center.y);
  }
}

std::unique_ptr< novikov::Shape > novikov::Polygon::clone() const
{
  return std::make_unique< Polygon >(*this);
}
