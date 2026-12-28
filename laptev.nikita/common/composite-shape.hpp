#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "base-types.hpp"
#include "shape.hpp"

namespace laptev
{
  // Dynamic array of shapes that owns the shapes it stores.
  //
  // Ownership:
  //  * Every Shape* given to the composite must point to an object created with `new` that nobody else owns.
  //    On success the composite becomes the owner; if the call throws, the caller remains the owner.
  //  * The composite never stores the same address twice.
  //  * Copying is deep (Shape::clone()); moving transfers ownership and leaves the source empty.
  //
  // Errors (the behavior of every method on invalid input is part of this interface):
  //  * std::out_of_range     - invalid index / position (see the comment of each method);
  //  * std::invalid_argument - null Shape*; a Shape* that is already stored (append/preappend/add only);
  //                            moving the shapes of a composite into itself (append/preappend/add only).
  //  * std::bad_alloc        - out of memory; the composite is left unchanged (strong guarantee).
  //
  // The overloads that modify the composite are chosen for non-const objects. The const overloads leave
  // *this untouched and return a NEW composite (a deep copy of *this plus the added shapes), so they are
  // selected only when called on a const object or a const reference.
  class CompositeShape
  {
  public:
    // Creates an empty composite.
    CompositeShape();
    // Deep copy: every shape is cloned.
    CompositeShape(const CompositeShape& other);
    // Takes over the shapes of `other`, which becomes empty.
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    // Destroys all stored shapes.
    ~CompositeShape();

    // ---- adding shapes ----
    // preappend / append / add(pos, ...): each exists in six overloads:
    //   (Shape* | const CompositeShape& | CompositeShape&&) x (modifies *this | const, returns a new composite).
    // Shapes of another composite are cloned (const&) or taken over (&&, the source becomes empty).
    // add(pos, ...) inserts before the shape that was at `pos`; pos == size() appends.
    // Throws std::out_of_range if pos > size() (add only).
    void preappend(Shape* shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(Shape* shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void append(Shape* shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(Shape* shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void add(std::size_t pos, Shape* shape);
    void add(std::size_t pos, const CompositeShape& other);
    void add(std::size_t pos, CompositeShape&& other);
    CompositeShape add(std::size_t pos, Shape* shape) const;
    CompositeShape add(std::size_t pos, const CompositeShape& other) const;
    CompositeShape add(std::size_t pos, CompositeShape&& other) const;

    // ---- merging shapes ----
    // premerge / merge / mergeAt(pos, ...): like preappend / append / add, but a shape whose address is
    // already stored is not added again (it keeps its position). Return the number of eliminated duplicates.
    // Because shapes of const& sources are cloned and shapes of && sources are taken over, duplicates can
    // appear only when the same Shape* is merged twice or when a composite is merged with itself.
    // Throws std::invalid_argument for a null Shape*; std::out_of_range if pos > size() (mergeAt only).
    std::size_t premerge(Shape* shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);

    std::size_t merge(Shape* shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);

    std::size_t mergeAt(std::size_t pos, Shape* shape);
    std::size_t mergeAt(std::size_t pos, const CompositeShape& other);
    std::size_t mergeAt(std::size_t pos, CompositeShape&& other);

    // Remove repeated addresses (the first occurrence stays). The non-const overload works in place and
    // returns the number of removed entries; the const overload returns a new composite without duplicates.
    std::size_t merge();
    CompositeShape merge() const;

    // ---- access ----
    // first() / last(): throw std::out_of_range if the composite is empty.
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    // at(): throws std::out_of_range if index >= size().
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    // get(): NOT checked, the behavior is undefined if index >= size().
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    // ---- removing shapes ----
    // remove(): destroys the shape at `index`, the following shapes move one position down.
    //           Throws std::out_of_range (and changes nothing) if index >= size().
    void remove(std::size_t index);
    // dropFirst() / dropLast(): destroy the first / last shape.
    //           Throw std::out_of_range (and change nothing) if the composite is empty.
    void dropFirst();
    void dropLast();
    // clear(): destroys all shapes.
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    // Aggregate characteristics of the stored shapes (zero for an empty composite).
    double getArea() const;
    rectangle_t getFrameRect() const;

    void swap(CompositeShape& other) noexcept;

  private:
    Shape** shapes_;
    std::size_t size_;

    bool contains(const Shape* shape) const noexcept;
    void checkIndex(std::size_t index) const;
    void checkPosition(std::size_t pos) const;
    void requireNotEmpty() const;

    void insertRaw(std::size_t pos, Shape* const* items, std::size_t count);
    void releaseAll() noexcept;

    void addShape(std::size_t pos, Shape* shape);
    std::size_t addCopies(std::size_t pos, const CompositeShape& other, bool skip_known);
    std::size_t addMoved(std::size_t pos, CompositeShape& other, bool merging);
    std::size_t mergeShape(std::size_t pos, Shape* shape);
    std::size_t removeDuplicateAddresses() noexcept;
  };
}

#endif
