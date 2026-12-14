#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace cheberiak
{
    class CompositeShape
    {
        Shape** shape_;
        size_t k_;

    public:
        CompositeShape();
        CompositeShape(const CompositeShape& other);
        CompositeShape& operator=(const CompositeShape& other);
        CompositeShape(CompositeShape&& other);
        CompositeShape& operator=(CompositeShape&& other);
        ~CompositeShape();

        size_t size() const;
        bool empty() const;

        void append(const Shape& fig);

        Shape& at(size_t index);
        Shape& get(size_t index);
        const Shape& at(size_t index) const;
        const Shape& get(size_t index) const;

        Shape& first();
        const Shape& first() const;
        Shape& last();
        const Shape& last() const;

        void clear();
        void dropLast();
        void dropFirst();
        void remove(size_t index);

        void add(size_t index, const Shape& fig);
        void preappend(const Shape& fig);
    };
}

#endif
