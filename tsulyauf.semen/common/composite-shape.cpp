#include "./shapes/composite-shape.hpp"

#include <cstddef>
#include <stdexcept>

#include "shapes/shape.hpp"

tsulyauf::CompositeShape::CompositeShape() noexcept:
  size_(0),
  array_(nullptr)
{}

tsulyauf::CompositeShape::CompositeShape(const Shape* const* src, std::size_t src_size):
  size_(src_size),
  array_(nullptr)
{
  if (src_size > 0 && !src)
  {
    throw std::invalid_argument("Zero pointer array!");
  }
  array_ = cloneArray(src, src_size);
}

tsulyauf::CompositeShape::CompositeShape(const CompositeShape& other):
  CompositeShape(other.array_, other.size_)
{}

tsulyauf::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  CompositeShape()
{
  swap(other);
}

tsulyauf::CompositeShape::~CompositeShape()
{
  clear();
}

tsulyauf::CompositeShape& tsulyauf::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape tmp(other);
    swap(tmp);
  }
  return *this;
}

tsulyauf::CompositeShape& tsulyauf::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void tsulyauf::CompositeShape::preappend(Shape* shape)
{
  add(shape, 0);
}

void tsulyauf::CompositeShape::append(Shape* shape)
{
  add(shape, size_);
}

void tsulyauf::CompositeShape::add(Shape* shape, std::size_t pos)
{
  if (pos > size_)
  {
    throw std::out_of_range("Position out of range!");
  }
  if (!shape)
  {
    throw std::invalid_argument("Zero shape pointer!");
  }

  Shape** const tmp_array = new Shape*[size_ + 1];
  std::size_t i = 0;
  for (; i < pos; ++i)
  {
    tmp_array[i] = array_[i];
  }
  tmp_array[i++] = shape;
  for (; i < size_ + 1; ++i)
  {
    tmp_array[i] = array_[i - 1];
  }

  delete[] array_;
  array_ = tmp_array;
  ++size_;
}

tsulyauf::Shape& tsulyauf::CompositeShape::first()
{
  return at(0);
}

const tsulyauf::Shape& tsulyauf::CompositeShape::first() const
{
  return at(0);
}

tsulyauf::Shape& tsulyauf::CompositeShape::last()
{
  return at(size_ - 1);
}

const tsulyauf::Shape& tsulyauf::CompositeShape::last() const
{
  return at(size_ - 1);
}

tsulyauf::Shape& tsulyauf::CompositeShape::at(std::size_t pos)
{
  if (pos >= size_)
  {
    throw std::out_of_range("Index out of range!");
  }
  return get(pos);
}

const tsulyauf::Shape& tsulyauf::CompositeShape::at(std::size_t pos) const
{
  if (pos >= size_)
  {
    throw std::out_of_range("Index out of range!");
  }
  return get(pos);
}

tsulyauf::Shape& tsulyauf::CompositeShape::get(std::size_t pos) noexcept
{
  return *array_[pos];
}

const tsulyauf::Shape& tsulyauf::CompositeShape::get(std::size_t pos) const noexcept
{
  return *array_[pos];
}

void tsulyauf::CompositeShape::remove(std::size_t pos)
{
  if (pos >= size_)
  {
    throw std::out_of_range("Index out of range!");
  }

  if (size_ == 1)
  {
    clear();
    return;
  }

  Shape** const tmp = new Shape*[size_ - 1];
  std::size_t i = 0;
  for (; i < pos; ++i)
  {
    tmp[i] = array_[i];
  }
  for (; i < size_ - 1; ++i)
  {
    tmp[i] = array_[i + 1];
  }

  delete array_[pos];
  delete[] array_;
  array_ = tmp;
  --size_;
}

void tsulyauf::CompositeShape::dropFirst()
{
  remove(0);
}

void tsulyauf::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void tsulyauf::CompositeShape::clear() noexcept
{
  destroyArray(array_, size_);
  array_ = nullptr;
  size_ = 0;
}

std::size_t tsulyauf::CompositeShape::size() const noexcept
{
  return size_;
}

bool tsulyauf::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void tsulyauf::CompositeShape::destroyArray(Shape** array, std::size_t size) noexcept
{
  if (!array)
  {
    return;
  }
  for (std::size_t i = 0; i < size; ++i)
  {
    delete array[i];
  }
  delete[] array;
}

tsulyauf::Shape** tsulyauf::CompositeShape::cloneArray(const Shape* const* src, std::size_t src_size)
{
  if (src_size == 0)
  {
    return nullptr;
  }

  Shape** const tmp_array = new Shape*[src_size];
  std::size_t i = 0;
  try
  {
    for (; i < src_size; ++i)
    {
      if (!src[i])
      {
        throw std::invalid_argument("Zero shape pointer!");
      }
      tmp_array[i] = src[i]->clone();
    }
  }
  catch (...)
  {
    destroyArray(tmp_array, i);
    throw;
  }

  return tmp_array;
}

void tsulyauf::CompositeShape::swap(tsulyauf::CompositeShape& other) noexcept
{
  const std::size_t tmp_size = size_;
  size_ = other.size_;
  other.size_ = tmp_size;

  Shape** const tmp_array = array_;
  array_ = other.array_;
  other.array_ = tmp_array;
}
