#include "base-types.hpp"
#include "stdexcept"
#include "rectangle.hpp"


namespace cheberiak{
        rectangle::rectangle(const double width, const double height, const point_t pos)
            :width_(width), height_(height), pos_(pos) {
            if (width_ <= 0 || height_ <= 0) {
                throw std::invalid_argument("invalid_argument");
            }
        }
        double rectangle::getArea() const {
            return width_ * height_;
        };
        rectangle_t rectangle::getFrameRect() const {
            return rectangle_t{width_, height_, pos_};
        }
        void rectangle::move(const point_t point) {
            pos_ = point;
        }
        void rectangle::move(const double dx, const double dy) {
            pos_.x += dx;
            pos_.y += dy;
        }
        void rectangle::scale(const double k) {
            if (k<=0) {
                throw std::invalid_argument("invalid_argument");
            }
            width_ *= k;
            height_ *= k;
        }
};
