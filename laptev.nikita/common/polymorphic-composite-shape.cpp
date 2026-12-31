#include "polymorphic-composite-shape.hpp"

#include "base-types.hpp"
#include "shape-utils.hpp"

namespace laptev
{
  PolymorphicCompositeShape::PolymorphicCompositeShape(const CompositeShape& shapes):
    shapes_(shapes)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(CompositeShape&& shapes) noexcept:
    shapes_(static_cast< CompositeShape&& >(shapes))
  {}

  double PolymorphicCompositeShape::getArea() const
  {
    return shapes_.getArea();
  }

  rectangle_t PolymorphicCompositeShape::getFrameRect() const
  {
    return shapes_.getFrameRect();
  }

  void PolymorphicCompositeShape::move(const point_t& pos)
  {
    const point_t center = shapes_.getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }

  void PolymorphicCompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < shapes_.size(); ++i)
    {
      shapes_.get(i).move(dx, dy);
    }
  }

  void PolymorphicCompositeShape::scale(double k)
  {
    requirePositive(k, "PolymorphicCompositeShape: scaling factor must be finite and positive");

    const point_t center = shapes_.getFrameRect().pos;

    for (std::size_t i = 0; i < shapes_.size(); ++i)
    {
      scaleShapeRelativeToPoint(shapes_.get(i), center, k);
    }
  }

  PolymorphicCompositeShape* PolymorphicCompositeShape::clone() const
  {
    return new PolymorphicCompositeShape(*this);
  }

  void PolymorphicCompositeShape::preappend(Shape* shape)
  {
    shapes_.preappend(shape);
  }

  void PolymorphicCompositeShape::preappend(const CompositeShape& other)
  {
    shapes_.preappend(other);
  }

  void PolymorphicCompositeShape::preappend(CompositeShape&& other)
  {
    shapes_.preappend(static_cast< CompositeShape&& >(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::preappend(Shape* shape) const
  {
    return PolymorphicCompositeShape(shapes_.preappend(shape));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::preappend(const CompositeShape& other) const
  {
    return PolymorphicCompositeShape(shapes_.preappend(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::preappend(CompositeShape&& other) const
  {
    return PolymorphicCompositeShape(shapes_.preappend(static_cast< CompositeShape&& >(other)));
  }

  void PolymorphicCompositeShape::append(Shape* shape)
  {
    shapes_.append(shape);
  }

  void PolymorphicCompositeShape::append(const CompositeShape& other)
  {
    shapes_.append(other);
  }

  void PolymorphicCompositeShape::append(CompositeShape&& other)
  {
    shapes_.append(static_cast< CompositeShape&& >(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::append(Shape* shape) const
  {
    return PolymorphicCompositeShape(shapes_.append(shape));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::append(const CompositeShape& other) const
  {
    return PolymorphicCompositeShape(shapes_.append(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::append(CompositeShape&& other) const
  {
    return PolymorphicCompositeShape(shapes_.append(static_cast< CompositeShape&& >(other)));
  }

  void PolymorphicCompositeShape::add(std::size_t pos, Shape* shape)
  {
    shapes_.add(pos, shape);
  }

  void PolymorphicCompositeShape::add(std::size_t pos, const CompositeShape& other)
  {
    shapes_.add(pos, other);
  }

  void PolymorphicCompositeShape::add(std::size_t pos, CompositeShape&& other)
  {
    shapes_.add(pos, static_cast< CompositeShape&& >(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::add(std::size_t pos, Shape* shape) const
  {
    return PolymorphicCompositeShape(shapes_.add(pos, shape));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::add(std::size_t pos, const CompositeShape& other) const
  {
    return PolymorphicCompositeShape(shapes_.add(pos, other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::add(std::size_t pos, CompositeShape&& other) const
  {
    return PolymorphicCompositeShape(shapes_.add(pos, static_cast< CompositeShape&& >(other)));
  }

  std::size_t PolymorphicCompositeShape::premerge(Shape* shape)
  {
    return shapes_.premerge(shape);
  }

  std::size_t PolymorphicCompositeShape::premerge(const CompositeShape& other)
  {
    return shapes_.premerge(other);
  }

  std::size_t PolymorphicCompositeShape::premerge(CompositeShape&& other)
  {
    return shapes_.premerge(static_cast< CompositeShape&& >(other));
  }

  std::size_t PolymorphicCompositeShape::merge(Shape* shape)
  {
    return shapes_.merge(shape);
  }

  std::size_t PolymorphicCompositeShape::merge(const CompositeShape& other)
  {
    return shapes_.merge(other);
  }

  std::size_t PolymorphicCompositeShape::merge(CompositeShape&& other)
  {
    return shapes_.merge(static_cast< CompositeShape&& >(other));
  }

  std::size_t PolymorphicCompositeShape::mergeAt(std::size_t pos, Shape* shape)
  {
    return shapes_.mergeAt(pos, shape);
  }

  std::size_t PolymorphicCompositeShape::mergeAt(std::size_t pos, const CompositeShape& other)
  {
    return shapes_.mergeAt(pos, other);
  }

  std::size_t PolymorphicCompositeShape::mergeAt(std::size_t pos, CompositeShape&& other)
  {
    return shapes_.mergeAt(pos, static_cast< CompositeShape&& >(other));
  }

  std::size_t PolymorphicCompositeShape::merge()
  {
    return shapes_.merge();
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::merge() const
  {
    return PolymorphicCompositeShape(shapes_.merge());
  }

  Shape& PolymorphicCompositeShape::first()
  {
    return shapes_.first();
  }

  const Shape& PolymorphicCompositeShape::first() const
  {
    return shapes_.first();
  }

  Shape& PolymorphicCompositeShape::last()
  {
    return shapes_.last();
  }

  const Shape& PolymorphicCompositeShape::last() const
  {
    return shapes_.last();
  }

  Shape& PolymorphicCompositeShape::at(std::size_t index)
  {
    return shapes_.at(index);
  }

  const Shape& PolymorphicCompositeShape::at(std::size_t index) const
  {
    return shapes_.at(index);
  }

  Shape& PolymorphicCompositeShape::get(std::size_t index)
  {
    return shapes_.get(index);
  }

  const Shape& PolymorphicCompositeShape::get(std::size_t index) const
  {
    return shapes_.get(index);
  }

  void PolymorphicCompositeShape::remove(std::size_t index)
  {
    shapes_.remove(index);
  }

  void PolymorphicCompositeShape::dropFirst()
  {
    shapes_.dropFirst();
  }

  void PolymorphicCompositeShape::dropLast()
  {
    shapes_.dropLast();
  }

  void PolymorphicCompositeShape::clear() noexcept
  {
    shapes_.clear();
  }

  std::size_t PolymorphicCompositeShape::size() const noexcept
  {
    return shapes_.size();
  }

  bool PolymorphicCompositeShape::empty() const noexcept
  {
    return shapes_.empty();
  }
}
