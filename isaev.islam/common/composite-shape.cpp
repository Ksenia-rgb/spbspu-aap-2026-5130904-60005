#include "shapes/composite-shape.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  constexpr double digit = 2.0;

  void destroy(isaev::Shape** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }

    delete[] shapes;
  }

  void scaleShapeAbout(isaev::Shape& shape, const isaev::point_t& center, double k)
  {
    const isaev::point_t before = shape.getFrameRect().pos;

    shape.scale(k);

    const isaev::point_t after = shape.getFrameRect().pos;

    const double target_x = center.x + (before.x - center.x) * k;
    const double target_y = center.y + (before.y - center.y) * k;

    shape.move(target_x - after.x, target_y - after.y);
  }
}

isaev::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

isaev::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }

  Shape** const copy = new Shape*[other.size_]();

  std::size_t i = 0;

  try
  {
    for (; i < other.size_; ++i)
    {
      copy[i] = other.shapes_[i]->clone();
    }
  }
  catch (...)
  {
    destroy(copy, i);
    throw;
  }

  shapes_ = copy;
  size_ = other.size_;
}

isaev::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

isaev::CompositeShape& isaev::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }

  return *this;
}

isaev::CompositeShape& isaev::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    CompositeShape copy;
    copy.shapes_ = other.shapes_;
    copy.size_ = other.size_;

    other.shapes_ = nullptr;
    other.size_ = 0;

    swap(copy);
  }

  return *this;
}

isaev::CompositeShape::~CompositeShape()
{
  destroy(shapes_, size_);
}

void isaev::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void isaev::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void isaev::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape: invalid index");
  }

  if (size_ == static_cast< std::size_t >(-1))
  {
    throw std::length_error("CompositeShape: size overflow");
  }

  Shape* const shape_copy = shape.clone();
  Shape** new_shapes = nullptr;

  try
  {
    new_shapes = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete shape_copy;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }

  new_shapes[index] = shape_copy;

  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;

  shapes_ = new_shapes;
  ++size_;
}

isaev::Shape& isaev::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: empty");
  }

  return *shapes_[0];
}

const isaev::Shape& isaev::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: empty");
  }

  return *shapes_[0];
}

isaev::Shape& isaev::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: empty");
  }

  return *shapes_[size_ - 1];
}

const isaev::Shape& isaev::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: empty");
  }

  return *shapes_[size_ - 1];
}

isaev::Shape& isaev::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: invalid index");
  }

  return *shapes_[index];
}

const isaev::Shape& isaev::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: invalid index");
  }

  return *shapes_[index];
}

isaev::Shape& isaev::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const isaev::Shape& isaev::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

void isaev::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: invalid index");
  }

  delete shapes_[index];

  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }

  --size_;
}

void isaev::CompositeShape::dropFirst()
{
  remove(0);
}

void isaev::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: empty");
  }

  remove(size_ - 1);
}

void isaev::CompositeShape::clear()
{
  destroy(shapes_, size_);

  shapes_ = nullptr;
  size_ = 0;
}

std::size_t isaev::CompositeShape::size() const
{
  return size_;
}

bool isaev::CompositeShape::empty() const
{
  return size_ == 0;
}

double isaev::CompositeShape::getArea() const
{
  double total = 0.0;

  for (std::size_t i = 0; i < size_; ++i)
  {
    total += shapes_[i]->getArea();
  }

  if (!std::isfinite(total))
  {
    throw std::overflow_error("CompositeShape: area overflow");
  }

  return total;
}

isaev::rectangle_t isaev::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }

  const rectangle_t first_frame = shapes_[0]->getFrameRect();

  double min_x = first_frame.pos.x - first_frame.width / digit;
  double max_x = first_frame.pos.x + first_frame.width / digit;
  double min_y = first_frame.pos.y - first_frame.height / digit;
  double max_y = first_frame.pos.y + first_frame.height / digit;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t frame = shapes_[i]->getFrameRect();

    const double left = frame.pos.x - frame.width / digit;
    const double right = frame.pos.x + frame.width / digit;
    const double bottom = frame.pos.y - frame.height / digit;
    const double top = frame.pos.y + frame.height / digit;

    if (left < min_x)
    {
      min_x = left;
    }
    if (right > max_x)
    {
      max_x = right;
    }
    if (bottom < min_y)
    {
      min_y = bottom;
    }
    if (top > max_y)
    {
      max_y = top;
    }
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;

  return {width, height, {min_x + width / digit, min_y + height / digit}};
}

void isaev::CompositeShape::move(const point_t& p)
{
  const point_t center = getFrameRect().pos;
  move(p.x - center.x, p.y - center.y);
}

void isaev::CompositeShape::move(double dx, double dy)
{
  CompositeShape copy(*this);

  for (std::size_t i = 0; i < copy.size_; ++i)
  {
    copy.shapes_[i]->move(dx, dy);
  }

  swap(copy);
}

void isaev::CompositeShape::scale(double k)
{
  if (!(k > 0.0) || !std::isfinite(k))
  {
    throw std::invalid_argument("CompositeShape: scale factor must be positive and finite");
  }

  CompositeShape copy(*this);
  const point_t center = getFrameRect().pos;

  for (std::size_t i = 0; i < copy.size_; ++i)
  {
    scaleShapeAbout(*copy.shapes_[i], center, k);
  }

  swap(copy);
}

isaev::Shape* isaev::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void isaev::CompositeShape::swap(CompositeShape& other) noexcept
{
  Shape** const temp_shapes = shapes_;
  shapes_ = other.shapes_;
  other.shapes_ = temp_shapes;

  const std::size_t temp_size = size_;
  size_ = other.size_;
  other.size_ = temp_size;
}
