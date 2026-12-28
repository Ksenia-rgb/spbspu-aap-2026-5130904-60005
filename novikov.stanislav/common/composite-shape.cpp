#include "shapes/composite-shape.hpp"

#include <stdexcept>

novikov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

novikov::CompositeShape::CompositeShape(const CompositeShape& other):
  CompositeShape()
{
  shapes_ = new Shape*[other.size_];
  for (; size_ < other.size_; ++size_)
  {
    shapes_[size_] = other.shapes_[size_]->clone();
  }
}

novikov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

novikov::CompositeShape::~CompositeShape()
{
  clear();
}

novikov::CompositeShape& novikov::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape copy(other);
  *this = static_cast< CompositeShape&& >(copy);
  return *this;
}

novikov::CompositeShape& novikov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

double novikov::CompositeShape::getArea() const
{
  double sum = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    sum += shapes_[i]->getArea();
  }
  return sum;
}

novikov::rectangle_t novikov::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    throw std::logic_error("Composite shape is empty");
  }

  const double half = 0.5;
  const rectangle_t first_frame = shapes_[0]->getFrameRect();
  double min_x = first_frame.pos.x - first_frame.width * half;
  double max_x = first_frame.pos.x + first_frame.width * half;
  double min_y = first_frame.pos.y - first_frame.height * half;
  double max_y = first_frame.pos.y + first_frame.height * half;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t frame = shapes_[i]->getFrameRect();
    const double left = frame.pos.x - frame.width * half;
    const double right = frame.pos.x + frame.width * half;
    const double bottom = frame.pos.y - frame.height * half;
    const double top = frame.pos.y + frame.height * half;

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

  const point_t center = {(min_x + max_x) * half, (min_y + max_y) * half};
  return {max_x - min_x, max_y - min_y, center};
}

void novikov::CompositeShape::move(const point_t& point)
{
  const point_t center = getFrameRect().pos;
  move(point.x - center.x, point.y - center.y);
}

void novikov::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void novikov::CompositeShape::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid coefficient");
  }

  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    const point_t before = shapes_[i]->getFrameRect().pos;
    shapes_[i]->scale(coefficient);
    const point_t after = shapes_[i]->getFrameRect().pos;

    const double dx = center.x + coefficient * (before.x - center.x) - after.x;
    const double dy = center.y + coefficient * (before.y - center.y) - after.y;
    shapes_[i]->move(dx, dy);
  }
}

novikov::Shape* novikov::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void novikov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void novikov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void novikov::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid shape index");
  }

  Shape** const new_shapes = new Shape*[size_ + 1];
  try
  {
    new_shapes[index] = shape.clone();
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

novikov::Shape& novikov::CompositeShape::first()
{
  return at(0);
}

const novikov::Shape& novikov::CompositeShape::first() const
{
  return at(0);
}

novikov::Shape& novikov::CompositeShape::last()
{
  return at(size_ - 1);
}

const novikov::Shape& novikov::CompositeShape::last() const
{
  return at(size_ - 1);
}

novikov::Shape& novikov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return *shapes_[index];
}

const novikov::Shape& novikov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return *shapes_[index];
}

novikov::Shape& novikov::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const novikov::Shape& novikov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void novikov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }

  Shape** const new_shapes = new Shape*[size_ - 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void novikov::CompositeShape::dropFirst()
{
  remove(0);
}

void novikov::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void novikov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t novikov::CompositeShape::size() const noexcept
{
  return size_;
}

bool novikov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
