#include "composite-shape.hpp"
#include <stdexcept>
#include <cstddef>

namespace novoydarskiy
{
  constexpr std::size_t INITIAL_CAPACITY = 4;

  CompositeShape::CompositeShape():
    items_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    items_(nullptr),
    size_(0),
    capacity_(0)
  {
    try
    {
      reserve(other.size_);
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        items_[size_++] = other.items_[i]->clone();
      }
    }
    catch (...)
    {
      clear();
      delete[] items_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    items_(other.items_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.items_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape tmp(other);
      swap(tmp);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] items_;
      items_ = other.items_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.items_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] items_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    Shape** const tmp_items = items_;
    items_ = other.items_;
    other.items_ = tmp_items;

    const std::size_t tmp_size = size_;
    size_ = other.size_;
    other.size_ = tmp_size;

    const std::size_t tmp_cap = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = tmp_cap;
  }

  void CompositeShape::ensureCapacity(std::size_t needed)
  {
    if (needed <= capacity_)
    {
      return;
    }
    std::size_t new_cap = capacity_ == 0 ? INITIAL_CAPACITY : capacity_ * 2;
    while (new_cap < needed)
    {
      new_cap *= 2;
    }
    reserve(new_cap);
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape** const fresh = new Shape*[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      fresh[i] = items_[i];
    }
    delete[] items_;
    items_ = fresh;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    if (size_ == 0)
    {
      delete[] items_;
      items_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape** const fresh = new Shape*[size_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      fresh[i] = items_[i];
    }
    delete[] items_;
    items_ = fresh;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::preappend(Shape&& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::append(Shape&& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape::add: index > size");
    }
    ensureCapacity(size_ + 1);
    for (std::size_t i = size_; i > index; --i)
    {
      items_[i] = items_[i - 1];
    }
    items_[index] = shape.clone();
    ++size_;
  }

  void CompositeShape::add(Shape&& shape, std::size_t index)
  {
    add(static_cast< const Shape& >(shape), index);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::first: empty");
    }
    return *items_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::first: empty");
    }
    return *items_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::last: empty");
    }
    return *items_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::last: empty");
    }
    return *items_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: bad index");
    }
    return *items_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: bad index");
    }
    return *items_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *items_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *items_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::remove: bad index");
    }
    delete items_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      items_[i] = items_[i + 1];
    }
    --size_;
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

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete items_[i];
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

  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total += items_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t fr = items_[0]->getFrameRect();
    double min_x = fr.pos.x - fr.width / DIVISOR_TWO;
    double max_x = fr.pos.x + fr.width / DIVISOR_TWO;
    double min_y = fr.pos.y - fr.height / DIVISOR_TWO;
    double max_y = fr.pos.y + fr.height / DIVISOR_TWO;
    for (std::size_t i = 1; i < size_; ++i)
    {
      fr = items_[i]->getFrameRect();
      const double lx = fr.pos.x - fr.width / DIVISOR_TWO;
      const double rx = fr.pos.x + fr.width / DIVISOR_TWO;
      const double ly = fr.pos.y - fr.height / DIVISOR_TWO;
      const double ry = fr.pos.y + fr.height / DIVISOR_TWO;
      if (lx < min_x)
      {
        min_x = lx;
      }
      if (rx > max_x)
      {
        max_x = rx;
      }
      if (ly < min_y)
      {
        min_y = ly;
      }
      if (ry > max_y)
      {
        max_y = ry;
      }
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / DIVISOR_TWO, (min_y + max_y) / DIVISOR_TWO}};
  }

  void CompositeShape::move(const point_t& pos)
  {
    const rectangle_t fr = getFrameRect();
    move(pos.x - fr.pos.x, pos.y - fr.pos.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      items_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("CompositeShape::scale: factor must be > 0");
    }
    if (empty())
    {
      return;
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t c = items_[i]->getFrameRect().pos;
      items_[i]->scale(factor);
      const point_t newC{center.x + (c.x - center.x) * factor, center.y + (c.y - center.y) * factor};
      items_[i]->move(newC);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
}
