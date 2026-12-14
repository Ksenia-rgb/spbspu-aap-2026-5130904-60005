#include "composite-shape.hpp"

#include <algorithm>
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

    Shape** new_shapes = new Shape*[other.size_];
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
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      other.shapes_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::append(const Shape& shape)
  {
    insertClone(shape, size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    insertClone(shape, 0);
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape::add: index is out of range");
    }
    insertClone(shape, index);
  }

  void CompositeShape::insertClone(const Shape& shape, std::size_t index)
  {
    Shape* new_shape = shape.clone();
    Shape** new_shapes = nullptr;

    try
    {
      new_shapes = new Shape*[size_ + 1];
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

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::remove: index is out of range");
    }

    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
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

    const rectangle_t first_frame = shapes_[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / 2.0;
    double max_x = first_frame.pos.x + first_frame.width / 2.0;
    double min_y = first_frame.pos.y - first_frame.height / 2.0;
    double max_y = first_frame.pos.y + first_frame.height / 2.0;

    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t frame = shapes_[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / 2.0);
      max_x = std::max(max_x, frame.pos.x + frame.width / 2.0);
      min_y = std::min(min_y, frame.pos.y - frame.height / 2.0);
      max_y = std::max(max_y, frame.pos.y + frame.height / 2.0);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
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
    if (k <= 0.0)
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
      const point_t old_pos = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move(center);
      shapes_[i]->scale(k);
      shapes_[i]->move((old_pos.x - center.x) * k, (old_pos.y - center.y) * k);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
