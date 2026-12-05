#include "./shapes/composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace andrijchuk
{
  namespace
  {
    const std::size_t initial_capacity = 4;
    const std::size_t growth_factor = 2;
  }

  CompositeShape::CompositeShape() noexcept:
    data_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    data_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }
    Shape ** const copy = new Shape *[other.size_];
    std::size_t done = 0;
    try
    {
      for (; done < other.size_; done++)
      {
        copy[done] = other.data_[done]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t i = 0; i < done; i++)
      {
        delete copy[i];
      }
      delete[] copy;
      throw;
    }
    data_ = copy;
    size_ = other.size_;
    capacity_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    data_(other.data_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other)
    {
      CompositeShape tmp(other);
      std::swap(data_, tmp.data_);
      std::swap(size_, tmp.size_);
      std::swap(capacity_, tmp.capacity_);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] data_;
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] data_;
  }

  double CompositeShape::getArea() const noexcept
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; i++)
    {
      total += data_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const noexcept
  {
    if (size_ == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    const rectangle_t first = data_[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (std::size_t i = 1; i < size_; i++)
    {
      const rectangle_t rect = data_[i]->getFrameRect();
      const double rect_left = rect.pos.x - rect.width / 2;
      const double rect_right = rect.pos.x + rect.width / 2;
      const double rect_bottom = rect.pos.y - rect.height / 2;
      const double rect_top = rect.pos.y + rect.height / 2;
      left = rect_left < left ? rect_left : left;
      right = rect_right > right ? rect_right : right;
      bottom = rect_bottom < bottom ? rect_bottom : bottom;
      top = rect_top > top ? rect_top : top;
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void CompositeShape::move(point_t pnt) noexcept
  {
    if (size_ == 0)
    {
      return;
    }
    const point_t center = getFrameRect().pos;
    move(pnt.x - center.x, pnt.y - center.y);
  }

  void CompositeShape::move(double dx, double dy) noexcept
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      data_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double mult)
  {
    if (mult <= min_mult)
    {
      throw std::invalid_argument("Incorrect multiplier");
    }
    if (size_ == 0)
    {
      return;
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; i++)
    {
      const point_t before = data_[i]->getFrameRect().pos;
      data_[i]->move(center);
      const point_t after = data_[i]->getFrameRect().pos;
      data_[i]->scale(mult);
      data_[i]->move(mult * (before.x - after.x), mult * (before.y - after.y));
    }
  }

  CompositeShape *CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape::add: index out of range");
    }
    Shape * const copy = shape.clone();
    if (size_ == capacity_)
    {
      const std::size_t new_capacity = capacity_ == 0 ? initial_capacity : capacity_ * growth_factor;
      Shape **new_data = nullptr;
      try
      {
        new_data = new Shape *[new_capacity];
      }
      catch (...)
      {
        delete copy;
        throw;
      }
      for (std::size_t i = 0; i < index; i++)
      {
        new_data[i] = data_[i];
      }
      new_data[index] = copy;
      for (std::size_t i = index; i < size_; i++)
      {
        new_data[i + 1] = data_[i];
      }
      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }
    else
    {
      for (std::size_t i = size_; i > index; i--)
      {
        data_[i] = data_[i - 1];
      }
      data_[index] = copy;
    }
    size_++;
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape::last: empty");
    }
    return *data_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape::last: empty");
    }
    return *data_[size_ - 1];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return *data_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return *data_[index];
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *data_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *data_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::remove: index out of range");
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; i++)
    {
      data_[i] = data_[i + 1];
    }
    size_--;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape::dropLast: empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      delete data_[i];
    }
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

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape ** const new_data = new Shape *[new_capacity];
    for (std::size_t i = 0; i < size_; i++)
    {
      new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_)
    {
      return;
    }
    Shape ** const new_data = size_ == 0 ? nullptr : new Shape *[size_];
    for (std::size_t i = 0; i < size_; i++)
    {
      new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
}
