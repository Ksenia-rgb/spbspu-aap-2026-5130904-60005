#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <limits>
#include "../shapes/base-types.hpp"
#include "../shapes/shape.hpp"
#include "../shapes/diamond.hpp"
#include "../shapes/rectangle.hpp"
#include "../shapes/rubber.hpp"
namespace yasko
{
    class CompositeShape
    {
    public:
        CompositeShape();
        CompositeShape(const Shape *const *shapes, std::size_t n);
        CompositeShape(const CompositeShape &other);
        CompositeShape(CompositeShape &&other) noexcept;

        CompositeShape &operator=(const CompositeShape &other);
        CompositeShape &operator=(CompositeShape &&other);

        ~CompositeShape();

        void add(const Shape &shape, std::size_t idx);
        void preappend(const Shape &shape);
        void append(const Shape &shape);
        Shape &last();
        const Shape &last() const;
        Shape &first();
        const Shape &first() const;
        Shape &at(std::size_t idx);
        const Shape &at(std::size_t idx) const;
        Shape &get(std::size_t idx);
        const Shape &get(std::size_t idx) const;
        void remove(std::size_t idx);
        void dropFirst();
        void dropLast();
        void clear();
        std::size_t size() const;
        bool empty() const;
        void reserve(std::size_t new_cap);
        void shrink();
        std::size_t capacity() const;

    private:
        Shape **shapes_;
        std::size_t size_;
        std::size_t capacity_;
        void swap(CompositeShape &other) noexcept;
        void changeCapacity(std::size_t capacity);
    };
}
#endif