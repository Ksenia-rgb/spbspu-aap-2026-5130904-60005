#include "shapes/composite-shape.hpp"
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace kozinskiy
{
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    CompositeShape()
  {
    if (other.empty())
    {
      return;
    }
    shapes_ = new Shape* [other.size_]
    {
    };
    size_ = other.size_;
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i] = other.get(i).clone();
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    CompositeShape()
  {
    swap(other);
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

  CompositeShape::~CompositeShape()
  {
    clear();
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
      throw std::out_of_range("Invalid insertion index");
    }
    if (size_ == std::numeric_limits< std::size_t >::max())
    {
      throw std::length_error("Too many shapes");
    }

    std::unique_ptr< Shape > copy(shape.clone());
    Shape** const expanded = new Shape*[size_ + 1];
    for (std::size_t i = 0; i < index; ++i)
    {
      expanded[i] = shapes_[i];
    }
    expanded[index] = copy.release();
    for (std::size_t i = index; i < size_; ++i)
    {
      expanded[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = expanded;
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
    return at(empty() ? 0 : size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(empty() ? 0 : size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }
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

  void CompositeShape::remove(std::size_t index)
  {
    delete &at(index);
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
    if (empty())
    {
      clear();
    }
  }

  void CompositeShape::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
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

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
