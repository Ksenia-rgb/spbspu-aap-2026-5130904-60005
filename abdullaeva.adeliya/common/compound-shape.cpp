#include <shapes/compound-shape.hpp>

#include <limits>
#include <stdexcept>
#include <utility>

namespace abdullaeva {
  CompoundShape::CompoundShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompoundShape::CompoundShape(const CompoundShape &other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0) {
      return;
    }
    shapes_ = new Shape *[other.size_];
    try {
      for (; size_ < other.size_; size_++) {
        shapes_[size_] = other.shapes_[size_]->clone();
      }
    } catch (...) {
      clear();
      throw;
    }
  }

  CompoundShape::CompoundShape(CompoundShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompoundShape::~CompoundShape()
  {
    clear();
  }

  CompoundShape &CompoundShape::operator=(const CompoundShape &other)
  {
    if (this != &other) {
      CompoundShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompoundShape &CompoundShape::operator=(CompoundShape &&other) noexcept
  {
    if (this != &other) {
      CompoundShape moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  void CompoundShape::preappend(const Shape &shape)
  {
    add(shape, 0);
  }

  void CompoundShape::append(const Shape &shape)
  {
    add(shape, size_);
  }

  void CompoundShape::add(const Shape &shape, size_t pos)
  {
    if (pos > size_) {
      throw std::out_of_range("compound shape: position is out of range");
    }
    if (size_ == std::numeric_limits< size_t >::max()) {
      throw std::length_error("compound shape: too many shapes");
    }
    Shape **const shapes = new Shape *[size_ + 1];
    try {
      shapes[pos] = shape.clone();
    } catch (...) {
      delete[] shapes;
      throw;
    }
    for (size_t i = 0; i < pos; i++) {
      shapes[i] = shapes_[i];
    }
    for (size_t i = pos; i < size_; i++) {
      shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = shapes;
    size_++;
  }

  Shape &CompoundShape::first()
  {
    return at(0);
  }

  const Shape &CompoundShape::first() const
  {
    return at(0);
  }

  Shape &CompoundShape::last()
  {
    const CompoundShape &self = *this;
    return const_cast< Shape & >(self.last());
  }

  const Shape &CompoundShape::last() const
  {
    if (size_ == 0) {
      throw std::out_of_range("compound shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompoundShape::at(size_t pos)
  {
    const CompoundShape &self = *this;
    return const_cast< Shape & >(self.at(pos));
  }

  const Shape &CompoundShape::at(size_t pos) const
  {
    if (pos >= size_) {
      throw std::out_of_range("compound shape: index is out of range");
    }
    return *shapes_[pos];
  }

  Shape &CompoundShape::operator[](size_t pos) noexcept
  {
    return *shapes_[pos];
  }

  const Shape &CompoundShape::operator[](size_t pos) const noexcept
  {
    return *shapes_[pos];
  }

  void CompoundShape::remove(size_t pos)
  {
    if (pos >= size_) {
      throw std::out_of_range("compound shape: index is out of range");
    }
    delete shapes_[pos];
    for (size_t i = pos + 1; i < size_; i++) {
      shapes_[i - 1] = shapes_[i];
    }
    size_--;
    if (size_ == 0) {
      delete[] shapes_;
      shapes_ = nullptr;
    }
  }

  void CompoundShape::dropFirst()
  {
    remove(0);
  }

  void CompoundShape::dropLast()
  {
    if (size_ == 0) {
      throw std::out_of_range("compound shape is empty");
    }
    remove(size_ - 1);
  }

  void CompoundShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; i++) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompoundShape::size() const noexcept
  {
    return size_;
  }

  bool CompoundShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompoundShape::swap(CompoundShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
