#include "base-types.hpp"
#include "xquare.hpp"
#include "stdexcept"
#include <cmath>


namespace cheberiak{
    xquare::xquare(const double side, const point_t pos)
        :side_(side), pos_(pos) {
        if (side_ <= 0) {
            throw std::invalid_argument("invalid_argument");
        }
    }
    double xquare::getArea() const {
        double diagonal=side_*sqrt(2);
        return 0.5*diagonal * diagonal;
    };
    rectangle_t xquare::getFrameRect() const {
        double rectangle_side=side_*sqrt(2);
        return rectangle_t{rectangle_side, rectangle_side, pos_};
    }
    void xquare::move(const point_t point) {
        pos_ = point;
    }
    void xquare::move(const double dx, const double dy) {
        pos_.x += dx;
        pos_.y += dy;
    }
    void xquare::scale(const double k) {
        if (k <= 0) {
            throw std::invalid_argument("invalid_argument");
        }
        side_ *= k;
    }
};
