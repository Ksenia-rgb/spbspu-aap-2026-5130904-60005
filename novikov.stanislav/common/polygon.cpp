#include "shapes/polygon.hpp"

#include <cmath>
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
  const std::size_t minVertexCount = 3;
  if ((vertices == nullptr) || (count_ < minVertexCount))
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

  point_t* newVertices = new point_t[other.count_];
  for (std::size_t i = 0; i < other.count_; ++i)
  {
    newVertices[i] = other.vertices_[i];
  }

  delete[] vertices_;
  vertices_ = newVertices;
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
  return std::abs(getTwiceArea()) / 2.0;
}

novikov::point_t novikov::Polygon::getCenter() const
{
  const double twiceArea = getTwiceArea();
  if (twiceArea == 0.0)
  {
    throw std::invalid_argument("Polygon area cannot be zero");
  }

  double centerX = 0.0;
  double centerY = 0.0;

  for (std::size_t i = 0; i < count_; ++i)
  {
    const std::size_t next = (i + 1) % count_;
    const double determinant = vertices_[i].x * vertices_[next].y - vertices_[next].x * vertices_[i].y;
    centerX += (vertices_[i].x + vertices_[next].x) * determinant;
    centerY += (vertices_[i].y + vertices_[next].y) * determinant;
  }
  return { centerX / (3.0 * twiceArea), centerY / (3.0 * twiceArea) };
}

novikov::rectangle_t novikov::Polygon::getFrameRect() const
{
  double minX = vertices_[0].x;
  double maxX = vertices_[0].x;
  double minY = vertices_[0].y;
  double maxY = vertices_[0].y;

  for (std::size_t i = 1; i < count_; ++i)
  {
    if (vertices_[i].x < minX)
    {
      minX = vertices_[i].x;
    }
    if (vertices_[i].x > maxX)
    {
      maxX = vertices_[i].x;
    }
    if (vertices_[i].y < minY)
    {
      minY = vertices_[i].y;
    }
    if (vertices_[i].y > maxY)
    {
      maxY = vertices_[i].y;
    }
  }

  const point_t center = { (minX + maxX) / 2.0, (minY + maxY) / 2.0 };
  return { maxX - minX, maxY - minY, center };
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
