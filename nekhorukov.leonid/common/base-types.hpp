#ifndef NEKHORUKOV_BASE_TYPES_HPP
#define NEKHORUKOV_BASE_TYPES_HPP

namespace nekhorukov
{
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
