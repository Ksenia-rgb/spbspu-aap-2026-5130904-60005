#include "shapes/composite-shape.hpp"
#include <cstddef>
#include <limits>
#include <stdexcept>
#include "shapes/shape.hpp"

psareva::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

psareva::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.size_ > 0 ? new Shape*[other.size_]() : nullptr),
  size_(0),
  capacity_(other.size_)
{
  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    delete[] shapes_;
    throw;
  }
}

psareva::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

psareva::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

psareva::CompositeShape& psareva::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    clear();
    delete[] shapes_;
    shapes_ = copy.shapes_;
    size_ = copy.size_;
    capacity_ = copy.capacity_;
    copy.shapes_ = nullptr;
    copy.size_ = 0;
    copy.capacity_ = 0;
  }
  return *this;
}

psareva::CompositeShape& psareva::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    delete[] shapes_;
    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

void psareva::CompositeShape::preappend(const Shape& shape)
{
  add(shape, 0);
}

void psareva::CompositeShape::append(const Shape& shape)
{
  add(shape, size_);
}

void psareva::CompositeShape::add(const Shape& shape, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  Shape* const copy = shape.clone();
  try
  {
    if (size_ == capacity_)
    {
      const std::size_t growth_factor = 2;
      const std::size_t max_count = std::numeric_limits< std::size_t >::max();
      if (capacity_ > max_count / growth_factor)
      {
        throw std::length_error("CompositeShape capacity overflow");
      }
      const std::size_t next_capacity = (capacity_ == 0) ? 1 : (capacity_ * growth_factor);
      reserve(next_capacity);
    }
  }
  catch (...)
  {
    delete copy;
    throw;
  }
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = copy;
  ++size_;
}

psareva::Shape& psareva::CompositeShape::first()
{
  return at(0);
}

const psareva::Shape& psareva::CompositeShape::first() const
{
  return at(0);
}

psareva::Shape& psareva::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const psareva::Shape& psareva::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

psareva::Shape& psareva::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

const psareva::Shape& psareva::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

psareva::Shape& psareva::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const psareva::Shape& psareva::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

bool psareva::CompositeShape::remove(std::size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  shapes_[size_ - 1] = nullptr;
  --size_;
  return true;
}

bool psareva::CompositeShape::dropFirst() noexcept
{
  return remove(0);
}

bool psareva::CompositeShape::dropLast() noexcept
{
  return empty() ? false : remove(size_ - 1);
}

void psareva::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
    shapes_[i] = nullptr;
  }
  size_ = 0;
}

std::size_t psareva::CompositeShape::size() const noexcept
{
  return size_;
}

bool psareva::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void psareva::CompositeShape::reserve(std::size_t new_capacity)
{
  if (new_capacity <= capacity_)
  {
    return;
  }
  Shape** const next = new Shape*[new_capacity]();
  for (std::size_t i = 0; i < size_; ++i)
  {
    next[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  capacity_ = new_capacity;
}

void psareva::CompositeShape::shrink()
{
  if (size_ == capacity_)
  {
    return;
  }
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape** const next = new Shape*[size_]();
  for (std::size_t i = 0; i < size_; ++i)
  {
    next[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  capacity_ = size_;
}

std::size_t psareva::CompositeShape::capacity() const noexcept
{
  return capacity_;
}
