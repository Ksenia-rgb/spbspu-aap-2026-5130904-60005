#include "./shapes/poly-composite-shape.hpp"
#include <stdexcept>

namespace kirillin {

double PolyCompositeShape::getArea() const {
  double total = 0.0;
  for (std::size_t i = 0; i < size(); ++i) {
    const Shape *s = get(i);
    if (s)
      total += s->getArea();
  }
  return total;
}

rectangle_t PolyCompositeShape::getFrameRect() const {
  if (empty())
    return {0.0, 0.0, {0.0, 0.0}};

  bool first = true;
  double minX = 0, maxX = 0, minY = 0, maxY = 0;

  for (std::size_t i = 0; i < size(); ++i) {
    const Shape *s = get(i);
    if (!s)
      continue;
    rectangle_t fr = s->getFrameRect();
    double l = fr.pos.x - fr.width / 2.0;
    double r = fr.pos.x + fr.width / 2.0;
    double b = fr.pos.y - fr.height / 2.0;
    double t = fr.pos.y + fr.height / 2.0;
    if (first) {
      minX = l;
      maxX = r;
      minY = b;
      maxY = t;
      first = false;
    } else {
      if (l < minX)
        minX = l;
      if (r > maxX)
        maxX = r;
      if (b < minY)
        minY = b;
      if (t > maxY)
        maxY = t;
    }
  }
  if (first)
    return {0.0, 0.0, {0.0, 0.0}};

  point_t c{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
  center_ = c;
  return {maxX - minX, maxY - minY, c};
}

void PolyCompositeShape::move(point_t p) {
  rectangle_t fr = getFrameRect();
  move(p.x - fr.pos.x, p.y - fr.pos.y);
}

void PolyCompositeShape::move(double dx, double dy) {
  for (std::size_t i = 0; i < size(); ++i) {
    Shape *s = get(i);
    if (s)
      s->move(dx, dy);
  }
  center_.x += dx;
  center_.y += dy;
}

void PolyCompositeShape::scale(double k) {
  if (k <= 0.0)
    throw std::invalid_argument("Scale factor must be positive");
  rectangle_t fr = getFrameRect();
  point_t center = fr.pos;

  for (std::size_t i = 0; i < size(); ++i) {
    Shape *s = get(i);
    if (!s)
      continue;

    point_t childCenter = s->getFrameRect().pos;
    double offsetX = childCenter.x - center.x;
    double offsetY = childCenter.y - center.y;

    s->scale(k);

    point_t newPos{center.x + offsetX * k, center.y + offsetY * k};
    s->move(newPos);
  }
  center_ = center;
}

Shape *PolyCompositeShape::clone() const {
  PolyCompositeShape *r = new PolyCompositeShape();
  for (std::size_t i = 0; i < size(); ++i) {
    const Shape *s = get(i);
    if (s)
      r->append(s->clone());
  }
  return r;
}

} // namespace kirillin
