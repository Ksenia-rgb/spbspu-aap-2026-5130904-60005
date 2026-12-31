#include "composite-shape.hpp"

#include <cmath>
#include "../common/geometry.hpp"
#include <stdexcept>

namespace eliseev
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    CloneableShape** const new_shapes = new CloneableShape*[other.size_];
    std::size_t copied = 0;
    try
    {
      for (; copied < other.size_; ++copied)
      {
        new_shapes[copied] = other.shapes_[copied]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t i = 0; i < copied; ++i)
      {
        delete new_shapes[i];
      }
      delete[] new_shapes;
      throw;
    }

    shapes_ = new_shapes;
    size_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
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
      CompositeShape temp;
      temp.swap(other);
      swap(temp);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::append(const CloneableShape& shape)
  {
    insertClone(shape, size_);
  }

  void CompositeShape::preappend(const CloneableShape& shape)
  {
    insertClone(shape, 0);
  }

  void CompositeShape::add(const CloneableShape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape::add: index is out of range");
    }
    insertClone(shape, index);
  }

  void CompositeShape::insertClone(const CloneableShape& shape, std::size_t index)
  {
    CloneableShape* const new_shape = shape.clone();
    CloneableShape** new_shapes = nullptr;

    try
    {
      new_shapes = new CloneableShape*[size_ + 1];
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

  CloneableShape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  const CloneableShape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  CloneableShape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const CloneableShape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  CloneableShape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  const CloneableShape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  CloneableShape& CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const CloneableShape& CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  bool CompositeShape::remove(std::size_t index) noexcept
  {
    if (index >= size_)
    {
      return false;
    }

    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
    return true;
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
      delete shapes_[i];
    }
    size_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      area += shapes_[i]->getArea();
    }
    return area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("Cannot get frame rectangle of an empty CompositeShape");
    }

    rectangle_t frame = shapes_[0]->getFrameRect();
    for (std::size_t i = 1; i < size_; ++i)
    {
      frame = joinFrames(frame, shapes_[i]->getFrameRect());
    }
    return frame;
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::move(const point_t& pos)
  {
    if (empty())
    {
      throw std::logic_error("Cannot move an empty CompositeShape to a point");
    }
    const point_t current = getFrameRect().pos;
    move(pos.x - current.x, pos.y - current.y);
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0.0 || !std::isfinite(k))
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    if (empty())
    {
      throw std::logic_error("Cannot scale an empty CompositeShape");
    }

    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      scaleShape(*shapes_[i], center, k);
    }
  }

  CloneableShape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    CloneableShape** const temp = shapes_;
    const std::size_t count = size_;
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = temp;
    other.size_ = count;
  }
}
