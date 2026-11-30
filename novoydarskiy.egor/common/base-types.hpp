#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace novoydarskiy {
struct point_t {
  double x, y;
};

struct rectangle_t {
  double width, height;
  point_t pos;
};
} // namespace novoydarskiy

#endif
