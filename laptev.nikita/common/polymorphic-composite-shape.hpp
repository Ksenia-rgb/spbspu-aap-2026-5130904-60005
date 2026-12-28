#ifndef POLYMORPHIC_COMPOSITE_SHAPE_HPP
#define POLYMORPHIC_COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <utility>

#include "base-types.hpp"
#include "composite-shape.hpp"
#include "shape.hpp"

namespace laptev
{
  // A composite that can be used polymorphically: it is a Shape (so it can be stored inside another
  // composite, including another PolymorphicCompositeShape) and it supports the whole interface of
  // CompositeShape (same names, same ownership and error rules, see composite-shape.hpp).
  //
  // The storage is a CompositeShape member (composition, not inheritance); the interface of the container is
  // forwarded to it, so no logic is duplicated. The center of the figure is the center of its bounding
  // rectangle; scale() scales the stored shapes relative to that center.
  //
  // A nested composite is added as ONE shape: pass `new PolymorphicCompositeShape(...)` as a Shape*.
  // Passing a CompositeShape adds the shapes it contains.
  class PolymorphicCompositeShape: public Shape
  {
  private:
    CompositeShape shapes_;

  public:
    PolymorphicCompositeShape() = default;
    explicit PolymorphicCompositeShape(const CompositeShape& shapes);
    explicit PolymorphicCompositeShape(CompositeShape&& shapes) noexcept;

    // --- Shape ---
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    PolymorphicCompositeShape* clone() const override;

    // --- interface of CompositeShape ---
    // Modifying overloads (non-const object) forward to the container; the const overloads return a new
    // PolymorphicCompositeShape.
    template <class... Args> decltype(auto) preappend(Args&&... args)
    {
      return shapes_.preappend(std::forward<Args>(args)...);
    }

    template <class... Args> PolymorphicCompositeShape preappend(Args&&... args) const
    {
      return PolymorphicCompositeShape(shapes_.preappend(std::forward<Args>(args)...));
    }

    template <class... Args> decltype(auto) append(Args&&... args)
    {
      return shapes_.append(std::forward<Args>(args)...);
    }

    template <class... Args> PolymorphicCompositeShape append(Args&&... args) const
    {
      return PolymorphicCompositeShape(shapes_.append(std::forward<Args>(args)...));
    }

    template <class... Args> decltype(auto) add(std::size_t pos, Args&&... args)
    {
      return shapes_.add(pos, std::forward<Args>(args)...);
    }

    template <class... Args> PolymorphicCompositeShape add(std::size_t pos, Args&&... args) const
    {
      return PolymorphicCompositeShape(shapes_.add(pos, std::forward<Args>(args)...));
    }

    template <class... Args> decltype(auto) premerge(Args&&... args)
    {
      return shapes_.premerge(std::forward<Args>(args)...);
    }

    template <class... Args> decltype(auto) merge(Args&&... args)
    {
      return shapes_.merge(std::forward<Args>(args)...);
    }

    template <class... Args> PolymorphicCompositeShape merge(Args&&... args) const
    {
      return PolymorphicCompositeShape(shapes_.merge(std::forward<Args>(args)...));
    }

    template <class... Args> decltype(auto) mergeAt(std::size_t pos, Args&&... args)
    {
      return shapes_.mergeAt(pos, std::forward<Args>(args)...);
    }

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
  };
}

#endif
