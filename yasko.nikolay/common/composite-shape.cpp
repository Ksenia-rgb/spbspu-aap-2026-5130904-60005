#include "shapes/composite-shape.hpp"
#include <stdexcept>
yasko::CompositeShape::CompositeShape()
{
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}
yasko::CompositeShape::CompositeShape(const Shape *const *shapes, std::size_t n) : shapes_(n > 0 ? new Shape *[n] : nullptr), size_(0), capacity_(n)
{
    try
    {
        if (shapes == nullptr)
        {
            throw std::invalid_argument("CompositeShape: array of shapes is null");
        }
        for (; size_ < n; size_++)
        {
            if (shapes[size_] == nullptr)
            {
                throw std::invalid_argument("CompositeShape: array contains null shape");
            }
            shapes_[size_] = shapes[size_]->clone();
        }
    }
    catch (...)
    {
        clear();
        delete[] shapes_;
        throw;
    }
}
yasko::CompositeShape::CompositeShape(const CompositeShape &other) : shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr), size_(0), capacity_(other.size_)
{
    try
    {
        for (; size_ < other.size_; size_++)
        {
            shapes_[size_] = other.shapes_[size_]->clone();
        }
    }
    catch (...)
    {
        clear();
        delete[] shapes_;
        throw;
    }
}
yasko::CompositeShape::CompositeShape(CompositeShape &&other) noexcept : shapes_(other.shapes_), size_(other.size_), capacity_(other.capacity_)
{
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}
yasko::CompositeShape &yasko::CompositeShape::operator=(const CompositeShape &other)
{
    CompositeShape copy(other);
    swap(copy);
    return *this;
}
yasko::CompositeShape &yasko::CompositeShape::operator=(CompositeShape &&other)
{
    if (this != &other)
    {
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
yasko::CompositeShape::~CompositeShape()
{
    clear();
    delete[] shapes_;
}
void yasko::CompositeShape::add(const Shape &shape, std::size_t idx)
{
    if (idx > size_)
    {
        throw std::out_of_range("CompositeShape::add: index is out of range");
    }
    Shape *copy = shape.clone();
    if (size_ == capacity_)
    {
        try
        {
            changeCapacity(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        catch (...)
        {
            delete copy;
            throw;
        }
    }
    for (size_t i = size_; i > idx; i--)
    {
        shapes_[i] = shapes_[i - 1];
    }
    shapes_[idx] = copy;
    size_++;
}
void yasko::CompositeShape::preappend(const Shape &shape)
{
    add(shape, 0);
}
void yasko::CompositeShape::append(const Shape &shape)
{
    add(shape, size_);
}
yasko::Shape &yasko::CompositeShape::last()
{
    if (empty())
    {
        throw std::out_of_range("CompositeShape::last: composite is empty");
    }
    return *shapes_[size_ - 1];
}
const yasko::Shape &yasko::CompositeShape::last() const
{
    if (empty())
    {
        throw std::out_of_range("CompositeShape::last: composite is empty");
    }
    return *shapes_[size_ - 1];
}
yasko::Shape &yasko::CompositeShape::first()
{
    if (empty())
    {
        throw std::out_of_range("CompositeShape::first: composite is empty");
    }
    return *shapes_[0];
}
const yasko::Shape &yasko::CompositeShape::first() const
{
    if (empty())
    {
        throw std::out_of_range("CompositeShape::first: composite is empty");
    }
    return *shapes_[0];
}
yasko::Shape &yasko::CompositeShape::at(std::size_t idx)
{
    if (idx >= size_)
    {
        throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[idx];
}
const yasko::Shape &yasko::CompositeShape::at(std::size_t idx) const
{
    if (idx >= size_)
    {
        throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[idx];
}
yasko::Shape &yasko::CompositeShape::get(std::size_t idx)
{
    return *shapes_[idx];
}
const yasko::Shape &yasko::CompositeShape::get(std::size_t idx) const
{
    return *shapes_[idx];
}
void yasko::CompositeShape::remove(std::size_t idx)
{
    if (idx >= size_)
    {
        throw std::out_of_range("CompositeShape::remove: index is out of range");
    }
    Shape *removed = shapes_[idx];
    for (size_t i = idx + 1; i < size_; i++)
    {
        shapes_[i - 1] = shapes_[i];
    }
    delete removed;
    size_--;
    shapes_[size_] = nullptr;
}
void yasko::CompositeShape::dropFirst()
{
    remove(0);
}
void yasko::CompositeShape::dropLast()
{
    remove(size_ - 1);
}
void yasko::CompositeShape::clear()
{
    for (size_t i = 0; i < size_; i++)
    {
        delete shapes_[i];
    }
    size_ = 0;
}
std::size_t yasko::CompositeShape::size() const
{
    return size_;
}

bool yasko::CompositeShape::empty() const
{
    return size_ == 0;
}
void yasko::CompositeShape::reserve(std::size_t new_cap)
{
    if (new_cap > capacity_)
    {
        changeCapacity(new_cap);
    }
}
void yasko::CompositeShape::shrink()
{
    if (capacity_ > size_)
    {
        changeCapacity(size_);
    }
}
std::size_t yasko::CompositeShape::capacity() const
{
    return capacity_;
}
void yasko::CompositeShape::swap(CompositeShape &other) noexcept
{
    Shape **shapes = shapes_;
    const size_t size = size_;
    const size_t capacity = capacity_;
    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.shapes_ = shapes;
    other.size_ = size;
    other.capacity_ = capacity;
}
void yasko::CompositeShape::changeCapacity(std::size_t capacity)
{
    Shape **shapes = capacity > 0 ? new Shape *[capacity] : nullptr;
    for (size_t i = 0; i < size_; i++)
    {
        shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = shapes;
    capacity_ = capacity;
}