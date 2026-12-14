#include <iostream>
#include <cstddef>
#include <stdexcept>
#include "./shapes/composite-shape.hpp"
#include "./shapes/shape.hpp"

namespace cheberiak
{
  CompositeShape::CompositeShape():
    shape_(nullptr),
    k_(0)
  {}
  CompositeShape::CompositeShape(const CompositeShape& other):
    shape_(nullptr),
    k_(0)
  {
    Shape** const temp = new Shape* [other.k_]
    {
    };
    try
    {
      for (size_t i = 0; i < other.k_; i++)
      {
        temp[i] = other.shape_[i]->clone();
      }
    }
    catch (...)
    {
      for (size_t i = 0; i < other.k_; i++)
      {
        delete temp[i];
      }
      delete[] temp;
      throw;
    }
    shape_ = temp;
    k_ = other.k_;
  }
  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }
    CompositeShape temp(other);
    clear();
    shape_ = temp.shape_;
    k_ = temp.k_;
    temp.shape_ = nullptr;
    temp.k_ = 0;
    return *this;
  }
  CompositeShape::CompositeShape(CompositeShape&& other)
  {
    shape_ = other.shape_;
    other.shape_ = nullptr;
    k_ = other.k_;
    other.k_ = 0;
  }
  CompositeShape& CompositeShape::operator=(CompositeShape&& other)
  {
    if (this == &other)
    {
      return *this;
    }
    clear();
    shape_ = other.shape_;
    other.shape_ = nullptr;
    k_ = other.k_;
    other.k_ = 0;
    return *this;
  }
  CompositeShape::~CompositeShape()
  {
    for (size_t i = 0; i < k_; i++)
    {
      delete shape_[i];
    }
    delete[] shape_;
  }
  size_t CompositeShape::size() const
  {
    return k_;
  }
  bool CompositeShape::empty() const
  {
    if (k_ == 0)
    {
      return true;
    }
    return false;
  };
  void CompositeShape::append(const Shape& fig)
  {
    Shape** const new_shape = new Shape*[k_ + 1];
    for (size_t i = 0; i < k_; i++)
    {
      new_shape[i] = shape_[i];
    }
    try
    {
      new_shape[k_] = fig.clone();
    }
    catch (...)
    {
      delete[] new_shape;
      throw;
    }
    delete[] shape_;
    shape_ = new_shape;
    k_ = k_ + 1;
  }
  Shape& CompositeShape::at(size_t index)
  {
    if (index >= k_)
    {
      throw std::out_of_range("Invalid index");
    }
    return *shape_[index];
  }
  Shape& CompositeShape::get(size_t index)
  {
    return at(index);
  }
  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= k_)
    {
      throw std::out_of_range("Invalid index");
    }
    return *shape_[index];
  }
  const Shape& CompositeShape::get(size_t index) const
  {
    return at(index);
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
    return at(k_ - 1);
  }
  const Shape& CompositeShape::last() const
  {
    return at(k_ - 1);
  }
  void CompositeShape::clear()
  {
    for (size_t i = 0; i < k_; i++)
    {
      delete shape_[i];
    }
    delete[] shape_;
    shape_ = nullptr;
    k_ = 0;
  }
  void CompositeShape::dropLast()
  {
    if (k_ == 0)
    {
      throw std::out_of_range("Invalid index");
    }
    delete shape_[k_ - 1];
    k_ = k_ - 1;
  }
  void CompositeShape::dropFirst()
  {
    if (k_ == 0)
    {
      throw std::out_of_range("Invalid index");
    }
    delete shape_[0];
    for (size_t i = 0; i < k_ - 1; i++)
    {
      shape_[i] = shape_[i + 1];
    }
    k_ = k_ - 1;
  }
  void CompositeShape::remove(size_t index)
  {
    if (index >= k_)
    {
      throw std::out_of_range("Invalid index");
    }
    delete shape_[index];
    for (size_t i = index; i < k_ - 1; i++)
    {
      shape_[i] = shape_[i + 1];
    }
    k_ = k_ - 1;
  }
  void CompositeShape::add(size_t index, const Shape& fig)
  {
    if (index > k_)
    {
      throw std::out_of_range("Invalid index");
    }
    Shape** const temp_shape = new Shape*[k_ + 1];
    for (size_t i = 0; i < index; i++)
    {
      temp_shape[i] = shape_[i];
    }
    try
    {
      temp_shape[index] = fig.clone();
    }
    catch (...)
    {
      delete[] temp_shape;
      throw;
    }
    for (size_t i = index; i < k_; i++)
    {
      temp_shape[i + 1] = shape_[i];
    }
    delete[] shape_;
    shape_ = temp_shape;
    k_ = k_ + 1;
  }
  void CompositeShape::preappend(const Shape& fig)
  {
    add(0, fig);
  }
}
