#include <shapes/shapes.hpp>

void Shape::move(const point_t& new_pos)
{
  const point_t pos_now = getFrameRect().pos;
  move(new_pos.x - pos_now.x, new_pos.y - pos_now.y);
}
