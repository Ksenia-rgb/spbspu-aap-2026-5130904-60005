#include "composite-shape.hpp"
#include <memory>
#include <stdexcept>
#include <utility>

namespace
{
  using tanriverdikivanc::Shape;

  void destroyAll(Shape** shapes, std::size_t count) noexcept
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }

  Shape** cloneAll(Shape* const* source, std::size_t count)
  {
    if (count == 0)
    {
      return nullptr;
    }
    Shape** const result = new Shape*[count];
    std::size_t done = 0;
    try
    {
      for (; done < count; ++done)
      {
        result[done] = source[done]->clone();
      }
    }
    catch (...)
    {
      destroyAll(result, done);
      throw;
    }
    return result;
  }
}

tanriverdikivanc::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

tanriverdikivanc::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(cloneAll(other.shapes_, other.size_)),
  size_(other.size_)
{}

tanriverdikivanc::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

tanriverdikivanc::CompositeShape& tanriverdikivanc::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape copy(other);
  swap(copy);
  return *this;
}

tanriverdikivanc::CompositeShape& tanriverdikivanc::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  CompositeShape moved(std::move(other));
  swap(moved);
  return *this;
}

tanriverdikivanc::CompositeShape::~CompositeShape()
{
  destroyAll(shapes_, size_);
}

void tanriverdikivanc::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void tanriverdikivanc::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void tanriverdikivanc::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("composite shape index is out of range");
  }
  std::unique_ptr< Shape > copy(shape.clone());
  Shape** const next = new Shape*[size_ + 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = shapes_[i];
  }
  next[index] = copy.release();
  for (std::size_t i = index; i < size_; ++i)
  {
    next[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  ++size_;
}

tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::first()
{
  return at(0);
}

const tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::first() const
{
  return at(0);
}

tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  return item(size_ - 1);
}

const tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  return item(size_ - 1);
}

tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("composite shape index is out of range");
  }
  return item(index);
}

const tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("composite shape index is out of range");
  }
  return item(index);
}

tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::get(std::size_t index)
{
  return item(index);
}

const tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::get(std::size_t index) const
{
  return item(index);
}

void tanriverdikivanc::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("composite shape index is out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
}

void tanriverdikivanc::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  remove(0);
}

void tanriverdikivanc::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  remove(size_ - 1);
}

void tanriverdikivanc::CompositeShape::clear() noexcept
{
  destroyAll(shapes_, size_);
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t tanriverdikivanc::CompositeShape::size() const noexcept
{
  return size_;
}

bool tanriverdikivanc::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void tanriverdikivanc::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

tanriverdikivanc::Shape& tanriverdikivanc::CompositeShape::item(std::size_t index) const
{
  return *shapes_[index];
}
