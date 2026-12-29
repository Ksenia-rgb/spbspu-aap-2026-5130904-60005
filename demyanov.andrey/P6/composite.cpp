#include "composite.hpp"
#include <stdexcept>

namespace demyanov
{
  Composite::Composite():
    shapes_(nullptr),
    size_(0)
  {}

  Composite::Composite(const Composite &other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    shapes_ = new Shape *[other.size_];
    try
    {
      for (; size_ < other.size_; ++size_)
      {
        shapes_[size_] = other.shapes_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      delete[] shapes_;
      shapes_ = nullptr;
      throw;
    }
  }

  Composite::Composite(Composite &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  Composite &Composite::operator=(const Composite &other)
  {
    if (this != &other)
    {
      Composite copy(other);
      swap(copy);
    }
    return *this;
  }

  Composite &Composite::operator=(Composite &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      other.shapes_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  Composite::~Composite()
  {
    clear();
    delete[] shapes_;
  }

  void Composite::preappend(const Shape &shape)
  {
    add(shape, 0);
  }

  void Composite::append(const Shape &shape)
  {
    add(shape, size_);
  }

  void Composite::add(const Shape &shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Composite index is out of range");
    }

    Shape *const new_shape = shape.clone();
    Shape **new_shapes = nullptr;
    try
    {
      new_shapes = new Shape *[size_ + 1];
    }
    catch (...)
    {
      delete new_shape;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = new_shape;
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape &Composite::first()
  {
    return at(0);
  }

  const Shape &Composite::first() const
  {
    return at(0);
  }

  Shape &Composite::last()
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape &Composite::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &Composite::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &Composite::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite index is out of range");
    }
    return *shapes_[index];
  }

  Shape &Composite::get(std::size_t index)
  {
    return at(index);
  }

  const Shape &Composite::get(std::size_t index) const
  {
    return at(index);
  }

  void Composite::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Composite index is out of range");
    }

    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
  }

  void Composite::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void Composite::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  void Composite::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    size_ = 0;
  }

  std::size_t Composite::size() const noexcept
  {
    return size_;
  }

  bool Composite::empty() const noexcept
  {
    return size_ == 0;
  }

  void Composite::swap(Composite &other) noexcept
  {
    Shape **const temp_shapes = shapes_;
    shapes_ = other.shapes_;
    other.shapes_ = temp_shapes;
    const std::size_t temp_size = size_;
    size_ = other.size_;
    other.size_ = temp_size;
  }
}
