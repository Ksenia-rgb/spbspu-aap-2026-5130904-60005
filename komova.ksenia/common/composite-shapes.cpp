#include "shapes/composite-shapes.hpp"
#include <stdexcept>

namespace komova {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(new Shape *[other.size_]),
    size_(other.size_),
    capacity_(other.size_)
  {
    for (std::size_t i = 0; i < size_; ++i) {
      shapes_[i] = other.shapes_[i]->clone();
    }
  }
  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  CompositeShape::~CompositeShape()
  {
    freeShapes();
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }
  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other) {
      CompositeShape temp(other);
      *this = static_cast< CompositeShape && >(temp);
    }
    return *this;
  }
  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other) {
      freeShapes();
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
  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (size_t i = 0; i < size_; ++i) {
      total += shapes_[i]->getArea();
    }
    return total;
  }
  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty()) {
      throw std::logic_error("Composite shape is empty");
    }
    const double half = 0.5;
    const rectangle_t first_frame = shapes_[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width * half;
    double max_x = first_frame.pos.x + first_frame.width * half;
    double min_y = first_frame.pos.y - first_frame.height * half;
    double max_y = first_frame.pos.y + first_frame.height * half;
    for (size_t i = 1; i < size_; i++) {
      const rectangle_t frame = shapes_[i]->getFrameRect();
      const double left = frame.pos.x - frame.width * half;
      const double right = frame.pos.x + frame.width * half;
      const double bottom = frame.pos.y - frame.height * half;
      const double top = frame.pos.y + frame.height * half;
      if (left < min_x) {
        min_x = left;
      }
      if (right > max_x) {
        max_x = right;
      }
      if (bottom < min_y) {
        min_y = bottom;
      }
      if (top > max_y) {
        max_y = top;
      }
    }
    const point_t center = {(min_x + max_x) * half, (min_y + max_y) * half};
    return {max_x - min_x, max_y - min_y, center};
  }
  void CompositeShape::move(point_t pos)
  {
    const point_t center = getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }
  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; i++) {
      shapes_[i]->move(dx, dy);
    }
  }
  void CompositeShape::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Invalid coefficient");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; i++) {
      const point_t old_pos = shapes_[i]->getFrameRect().pos;
      shapes_[i]->scale(k);
      shapes_[i]->move(k * (old_pos.x - center.x), k * (old_pos.y - center.y));
    }
  }
  Shape *CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
  void CompositeShape::preappend(Shape &shape)
  {
    add(0, shape);
  }
  void CompositeShape::append(Shape &shape)
  {
    add(size_, shape);
  }
  void CompositeShape::add(size_t index, Shape &shape)
  {
    if (index > size_) {
      throw std::out_of_range("Invalid index");
    }
    Shape *const cloned = shape.clone();
    try {
      changeCapacity(size_ + 1);
    } catch (...) {
      delete cloned;
      throw std::overflow_error("Overflow error");
    }
    for (size_t i = size_; i > index; i--) {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = cloned;
    ++size_;
  }
  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Invalid index");
    }
    return *shapes_[index];
  }
  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Invalid index");
    }
    return *shapes_[index];
  }
  Shape &CompositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }
  const Shape &CompositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }
  Shape &CompositeShape::first()
  {
    if (empty()) {
      throw std::logic_error("Composite shape is empty");
    }
    return *shapes_[0];
  }
  const Shape &CompositeShape::first() const
  {
    if (empty()) {
      throw std::logic_error("Composite shape is empty");
    }
    return *shapes_[0];
  }
  Shape &CompositeShape::last()
  {
    if (empty()) {
      throw std::logic_error("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }
  const Shape &CompositeShape::last() const
  {
    if (empty()) {
      throw std::logic_error("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }
  void CompositeShape::remove(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Invalid index");
    }
    delete shapes_[index];
    for (size_t i = index; i + 1 < size_; i++) {
      shapes_[i] = shapes_[i + 1];
    }
    size_--;
  }
  void CompositeShape::dropFirst()
  {
    if (empty()) {
      throw std::logic_error("Composite shape is empty");
    }
    remove(0);
  }
  void CompositeShape::dropLast()
  {
    if (empty()) {
      throw std::logic_error("Composite shape is empty");
    }
    remove(size_ - 1);
  }
  void CompositeShape::clear() noexcept
  {
    freeShapes();
    size_ = 0;
  }
  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }
  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
  void CompositeShape::reserve(size_t new_cap)
  {
    if (new_cap > capacity_) {
      Shape **const shapes = new Shape *[new_cap];
      for (size_t i = 0; i < size_; i++) {
        shapes[i] = shapes_[i];
      }
      delete[] shapes_;
      shapes_ = shapes;
      capacity_ = new_cap;
    }
  }
  void CompositeShape::shrink()
  {
    if (size_ == 0) {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    if (size_ != capacity_) {
      Shape **const shapes = new Shape *[size_];
      for (size_t i = 0; i < size_; i++) {
        shapes[i] = shapes_[i];
      }
      delete[] shapes_;
      shapes_ = shapes;
      capacity_ = size_;
    }
  }
  size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
  void CompositeShape::changeCapacity(size_t new_cap)
  {
    Shape **const shapes = new_cap > 0 ? new Shape *[new_cap] : nullptr;
    for (size_t i = 0; i < size_; i++) {
      shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = shapes;
    capacity_ = new_cap;
  }
  void CompositeShape::freeShapes() noexcept
  {
    if (shapes_ != nullptr) {
      for (size_t i = 0; i < size_; i++) {
        delete shapes_[i];
        shapes_[i] = nullptr;
      }
    }
  }
}
