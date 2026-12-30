#include "shapes/composite-shape.hpp"
#include "shapes/shape.hpp"
#include <cstddef>
#include <stdexcept>

namespace belykov
{
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    CompositeShape()
  {
    if (!other.empty())
    {
      shapes_ = new Shape*[other.size_];
      for (; size_ < other.size_; ++size_)
      {
        shapes_[size_] = other.get(size_).clone();
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    CompositeShape()
  {
    swap(other);
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    Shape** const data = shapes_;
    shapes_ = other.shapes_;
    other.shapes_ = data;
    const std::size_t count = size_;
    size_ = other.size_;
    other.size_ = count;
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape: invalid insertion index");
    }
    Shape** const data = new Shape*[size_ + 1];
    try
    {
      data[index] = shape.clone();
    }
    catch (...)
    {
      delete[] data;
      throw;
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
      data[i < index ? i : i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = data;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  void CompositeShape::checkIndex(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: invalid index");
    }
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    checkIndex(index);
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    checkIndex(index);
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  bool CompositeShape::remove(std::size_t index) noexcept
  {
    if (index >= size_)
    {
      return false;
    }
    delete shapes_[index];
    --size_;
    for (std::size_t i = index; i < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    shapes_[size_] = nullptr;
    return true;
  }

  void CompositeShape::dropFirst() noexcept
  {
    remove(0);
  }

  void CompositeShape::dropLast() noexcept
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  Shape* const* CompositeShape::data() noexcept
  {
    return shapes_;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
}
