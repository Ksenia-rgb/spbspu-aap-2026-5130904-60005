#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace andrijchuk {
    
    const double min_length = 0.0;
    const double min_area = 0.0;
    const double min_mult = 0.0;

    struct point_t {
        double x, y;
    };

    struct rectangle_t {
        double width, height;
        point_t pos;
    };
}

#endif