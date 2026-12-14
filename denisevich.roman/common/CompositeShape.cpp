#include "shapes/CompositeShape.hpp"

#include <stdexcept>

denisevich::CompositeShape::CompositeShape():
  array_(nullptr),
  size_(0)
{
}

denisevich::CompositeShape::~CompositeShape()
{
  clear();
}

denisevich::CompositeShape::CompositeShape(const CompositeShape& other):
  array_(nullptr),
  size_(0)
{
  Shape** newArray = nullptr;
  if (other.size_ > 0)
  {
    newArray = new Shape*[other.size_]{};   // может бросить — объект не тронут
  }
  std::size_t allocated = 0;
  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      newArray[i] = other.array_[i]->clone();
      ++allocated;
    }
  }
  catch (...)
  {
    for (std::size_t j = 0; j < allocated; ++j)
    {
      delete newArray[j];
    }
    delete[] newArray;
    throw;
  }
  array_ = newArray;
  size_ = other.size_;
}

denisevich::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  array_(nullptr),
  size_(0)
{
  *this = std::move(other);
}

denisevich::CompositeShape& denisevich::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    array_ = other.array_;
    size_ = other.size_;
    other.size_ = 0;
    other.array_ = nullptr;
  }
  return *this;
}

denisevich::CompositeShape& denisevich::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    Shape** newArray = nullptr;
    if (other.size_ > 0)
    {
      newArray = new Shape*[other.size_]{};   // может бросить — объект не тронут
    }
    std::size_t allocated = 0;
    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        newArray[i] = other.array_[i]->clone();
        ++allocated;
      }
    }
    catch (...)
    {
      for (std::size_t j = 0; j < allocated; ++j)
      {
        delete newArray[j];
      }
      delete[] newArray;
      throw;
    }
    clear();
    array_ = newArray;
    size_ = other.size_;
  }
  return *this;
}

void denisevich::CompositeShape::preappend(const Shape& other)
{
  const std::size_t point = 0;
  add(other, point);
}

void denisevich::CompositeShape::append(const Shape& other)
{
  add(other, size_);
}

void denisevich::CompositeShape::add(const Shape& other, std::size_t k)
{
  if (k > size_)
  {
    throw std::out_of_range("CompositeShape.add() : invalid index");
  }
  Shape* cloned = other.clone();   // может бросить — array_ не тронут
  const std::size_t newsize = size_ + 1;
  Shape** temporary = nullptr;
  try
  {
    temporary = new Shape*[newsize];   // может бросить — cloned надо удалить
    for (std::size_t i = 0; i < k; ++i)
    {
      temporary[i] = array_[i];
    }
    temporary[k] = cloned;
    for (std::size_t i = k + 1; i < newsize; ++i)
    {
      temporary[i] = array_[i - 1];
    }
  }
  catch (...)
  {
    delete cloned;
    delete[] temporary;
    throw;
  }
  delete[] array_;
  array_ = temporary;
  size_ = newsize;
}

denisevich::Shape& denisevich::CompositeShape::last()
{
  if (size_ == 0)
  {
    throw std::invalid_argument("There is no Shapes yet");
  }
  return *(array_[size_ - 1]);
}

denisevich::Shape& denisevich::CompositeShape::first()
{
  if (size_ == 0)
  {
    throw std::invalid_argument("There is no Shapes yet");
  }
  return *(array_[0]);
}

const denisevich::Shape& denisevich::CompositeShape::last() const
{
  if (size_ == 0)
  {
    throw std::invalid_argument("There is no Shapes yet");
  }
  return *(array_[size_ - 1]);
}

const denisevich::Shape& denisevich::CompositeShape::first() const
{
  if (size_ == 0)
  {
    throw std::invalid_argument("There is no Shapes yet");
  }
  return *(array_[0]);
}

denisevich::Shape& denisevich::CompositeShape::at(std::size_t k)
{
  if (k >= size_)
  {
    throw std::out_of_range("CompositeShape.at() : invalid index");
  }
  return *array_[k];
}

const denisevich::Shape& denisevich::CompositeShape::at(std::size_t k) const
{
  if (k >= size_)
  {
    throw std::out_of_range("CompositeShape.at() : invalid index");
  }
  return *array_[k];
}

denisevich::Shape& denisevich::CompositeShape::get(std::size_t k)
{
  return *array_[k];
}

const denisevich::Shape& denisevich::CompositeShape::get(std::size_t k) const
{
  return *array_[k];
}

void denisevich::CompositeShape::remove(std::size_t k)
{
  if (k >= size_)
  {
    throw std::out_of_range("CompositeShape:remove: index is out of range");
  }
  const std::size_t newsize = size_ - 1;
  Shape** temporary = nullptr;
  if (newsize > 0)
  {
    temporary = new Shape*[newsize];
  }
  for (std::size_t i = 0; i < k; ++i)
  {
    temporary[i] = array_[i];
  }
  for (std::size_t i = k + 1; i < size_; ++i)
  {
    temporary[i - 1] = array_[i];
  }
  delete array_[k];
  delete[] array_;
  array_ = temporary;
  size_ = newsize;
}

void denisevich::CompositeShape::dropFirst()
{
  remove(0);
}

void denisevich::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void denisevich::CompositeShape::clear()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete array_[i];
  }
  delete[] array_;
  array_ = nullptr;
  size_ = 0;
}

std::size_t denisevich::CompositeShape::size() const
{
  return size_;
}

bool denisevich::CompositeShape::empty() const
{
  return size_ == 0;
}
