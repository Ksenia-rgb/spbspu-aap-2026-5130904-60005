#include "composite-shape.hpp"

#include <cstddef>
#include <stdexcept>

nekhorukov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

nekhorukov::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }
  Shape **const new_shapes = new Shape *[other.size_];
  std::size_t copied = 0;
  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      new_shapes[i] = other.shapes_[i]->clone();
      ++copied;
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < copied; ++i)
    {
      delete new_shapes[i];
    }
    delete[] new_shapes;
    throw;
  }
  shapes_ = new_shapes;
  size_ = other.size_;
}

nekhorukov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

nekhorukov::CompositeShape::~CompositeShape()
{
  clear();
}

nekhorukov::CompositeShape &nekhorukov::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape tmp(other);
    swap(tmp);
  }
  return *this;
}

nekhorukov::CompositeShape &nekhorukov::CompositeShape::operator=(CompositeShape &&other) noexcept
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

void nekhorukov::CompositeShape::swap(CompositeShape &other) noexcept
{
  Shape **const tmp_shapes = shapes_;
  shapes_ = other.shapes_;
  other.shapes_ = tmp_shapes;
  const std::size_t tmp_size = size_;
  size_ = other.size_;
  other.size_ = tmp_size;
}

void nekhorukov::CompositeShape::add(const Shape &shape, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape::add index out of range");
  }
  Shape **const new_shapes = new Shape *[size_ + 1];
  try
  {
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = shape.clone();
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

void nekhorukov::CompositeShape::append(const Shape &shape)
{
  add(shape, size_);
}

void nekhorukov::CompositeShape::preappend(const Shape &shape)
{
  add(shape, 0);
}

void nekhorukov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape::remove index out of range");
  }
  Shape **new_shapes = nullptr;
  if (size_ > 1)
  {
    new_shapes = new Shape *[size_ - 1];
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      new_shapes[i - 1] = shapes_[i];
    }
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void nekhorukov::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  remove(0);
}

void nekhorukov::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void nekhorukov::CompositeShape::clear()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

nekhorukov::Shape &nekhorukov::CompositeShape::first()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[0];
}

const nekhorukov::Shape &nekhorukov::CompositeShape::first() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[0];
}

nekhorukov::Shape &nekhorukov::CompositeShape::last()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const nekhorukov::Shape &nekhorukov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

nekhorukov::Shape &nekhorukov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape::at index out of range");
  }
  return *shapes_[index];
}

const nekhorukov::Shape &nekhorukov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape::at index out of range");
  }
  return *shapes_[index];
}

nekhorukov::Shape &nekhorukov::CompositeShape::operator[](std::size_t index)
{
  return *shapes_[index];
}

const nekhorukov::Shape &nekhorukov::CompositeShape::operator[](std::size_t index) const
{
  return *shapes_[index];
}

std::size_t nekhorukov::CompositeShape::size() const
{
  return size_;
}

bool nekhorukov::CompositeShape::empty() const
{
  return size_ == 0;
}
