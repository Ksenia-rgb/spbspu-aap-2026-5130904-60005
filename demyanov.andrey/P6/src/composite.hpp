#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP

#include "../../common/shapes/shape.hpp"
#include <cstddef>

namespace demyanov
{
  class Composite
  {
  public:
    Composite();
    Composite(const Composite &other);
    Composite(Composite &&other) noexcept;
    Composite & operator=(const Composite &other);
    Composite & operator=(Composite &&other) noexcept;
    ~Composite();

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(const Shape &shape, std::size_t index);

    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    Shape & get(std::size_t index);
    const Shape & get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape **shapes_;
    std::size_t size_;

    void swap(Composite &other) noexcept;
  };
}

#endif
