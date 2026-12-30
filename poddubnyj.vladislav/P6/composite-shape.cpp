#include "composite-shape.hpp"
#include <stdexcept>

poddubnyj::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

poddubnyj::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr),
  size_(other.size_),
  capacity_(other.size_)
{
  std::size_t i = 0;
  try {
    for (; i < size_; ++i) {
      shapes_[i] = other.shapes_[i]->clone();
    }
  } catch (...) {
    for (std::size_t j = 0; j < i; ++j) {
      delete shapes_[j];
    }
    delete[] shapes_;
    throw;
  }
}

poddubnyj::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

poddubnyj::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

poddubnyj::CompositeShape &poddubnyj::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other) {
    CompositeShape temp(other);

    Shape **const tmp_shapes = shapes_;
    shapes_ = temp.shapes_;
    temp.shapes_ = tmp_shapes;

    const std::size_t tmp_size = size_;
    size_ = temp.size_;
    temp.size_ = tmp_size;

    const std::size_t tmp_cap = capacity_;
    capacity_ = temp.capacity_;
    temp.capacity_ = tmp_cap;
  }
  return *this;
}

poddubnyj::CompositeShape &poddubnyj::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other) {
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

void poddubnyj::CompositeShape::reserve(std::size_t new_cap)
{
  if (new_cap <= capacity_) {
    return;
  }
  Shape **const new_shapes = new Shape *[new_cap];
  for (std::size_t i = 0; i < size_; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_cap;
}

void poddubnyj::CompositeShape::shrink()
{
  if (capacity_ == size_) {
    return;
  }
  if (size_ == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape **const new_shapes = new Shape *[size_];
  for (std::size_t i = 0; i < size_; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = size_;
}

std::size_t poddubnyj::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

void poddubnyj::CompositeShape::add(std::size_t index, const Shape *shape)
{
  if (shape == nullptr) {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (size_ == capacity_) {
    const std::size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
    reserve(new_cap);
  }
  Shape *const copy = shape->clone();
  for (std::size_t i = size_; i > index; --i) {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = copy;
  ++size_;
}

void poddubnyj::CompositeShape::append(const Shape *shape)
{
  add(size_, shape);
}

void poddubnyj::CompositeShape::preappend(const Shape *shape)
{
  add(0, shape);
}

poddubnyj::Shape &poddubnyj::CompositeShape::first()
{
  return at(0);
}

const poddubnyj::Shape &poddubnyj::CompositeShape::first() const
{
  return at(0);
}

poddubnyj::Shape &poddubnyj::CompositeShape::last()
{
  if (size_ == 0) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const poddubnyj::Shape &poddubnyj::CompositeShape::last() const
{
  if (size_ == 0) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

poddubnyj::Shape &poddubnyj::CompositeShape::at(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

const poddubnyj::Shape &poddubnyj::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

poddubnyj::Shape &poddubnyj::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const poddubnyj::Shape &poddubnyj::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

void poddubnyj::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i) {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
}

void poddubnyj::CompositeShape::dropFirst()
{
  remove(0);
}

void poddubnyj::CompositeShape::dropLast()
{
  if (size_ == 0) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void poddubnyj::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }
  size_ = 0;
}

std::size_t poddubnyj::CompositeShape::size() const noexcept
{
  return size_;
}

bool poddubnyj::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
