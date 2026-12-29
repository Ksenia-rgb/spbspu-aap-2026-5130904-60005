#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <shapes/shapes.hpp>
#include <cstddef>

class Regular : public Shape
{
    size_t k_corner_;
    point_t pos_;
    double len_side_;

    public:

     Regular(const size_t& k_corner,point_t pos, double len_side);

     virtual double getArea() const override;
     virtual rectangle_t getFrameRect() const override;
     virtual void scale (double k) override;
     virtual void move (double dx, double dy) override;
};

#endif
