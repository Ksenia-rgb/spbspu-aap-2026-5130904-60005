#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace eliseev
{
  const double TWO = 2.0;

  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };
}

#endif
