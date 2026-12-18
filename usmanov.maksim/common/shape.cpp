#include "shape.hpp"
#include <stdexcept>

namespace usmanov
{
  void scaleShapes(Shape *const *shapes, std::size_t count, const point_t &center, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      if (shapes[i] == nullptr)
      {
        continue;
      }
      const point_t old_pos = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      shapes[i]->scale(k);
      const double dx = (old_pos.x - center.x) * k;
      const double dy = (old_pos.y - center.y) * k;
      shapes[i]->move(dx, dy);
    }
  }
}
