#include <iostream>
#include <stdexcept>
#include <limits>
#include <ostream>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/diamond.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/rubber.hpp"
#include "../common/shapes/shape.hpp"

namespace yasko
{
  const int good_ex = 0;
  const int bad_ex = 1;
  std::ostream &operator<<(std::ostream &out, point_t p)
  {
    return out << "{" << p.x << ", " << p.y << "}";
  }
  std::ostream &operator<<(std::ostream &out, rectangle_t rec)
  {
    return out << "[ " << rec.pos << ", " << rec.width << ", " << rec.height << " ]";
  }
  void print_inf(Shape **shapes, size_t n)
  {
    double sum_area = 0;
    double min_x = std::numeric_limits< double >::max();
    double max_x = std::numeric_limits< double >::lowest();
    double min_y = std::numeric_limits< double >::max();
    double max_y = std::numeric_limits< double >::lowest();
    for (size_t i = 0; i < n; i++)
    {
      const double area = shapes[i]->getArea();
      sum_area += area;
      const rectangle_t rec = shapes[i]->getFrameRect();
      double left = rec.pos.x - rec.width / 2;
      double right = rec.pos.x + rec.width / 2;
      double down = rec.pos.y - rec.height / 2;
      double top = rec.pos.y + rec.height / 2;
      min_x = left < min_x ? left : min_x;
      max_x = right > max_x ? right : max_x;
      min_y = down < min_y ? down : min_y;
      max_y = top > max_y ? top : max_y;
      std::cout << "Figure # " << i + 1 << ":\n";
      std::cout << "Area: " << area << "\n" << rec << "\n";
    }
    std::cout << "Total area = " << sum_area << "\n";
    const rectangle whole({min_x, min_y}, {max_x, max_y});
    const rectangle_t whole_rec = whole.getFrameRect();
    std::cout << "Whole_rectangle : " << whole_rec << "\n";
  }

  void scale(Shape **shapes, size_t n, point_t p, double k)
  {
    for (size_t i = 0; i < n; i++)
    {
      const point_t c1 = shapes[i]->getFrameRect().pos;
      shapes[i]->move(p);
      const point_t c2 = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(k);
      shapes[i]->move((c1.x - c2.x) * k, (c1.y - c2.y) * k);
    }
  }

}
int main()
{
  using namespace yasko;
  try
  {
    rectangle rec({1.0, 1.0}, 5, 6);
    diamond diam({2.0, 2.0}, 3, 4);
    rubber rub({3.0, 3.0}, 7, {4.0, 4.0}, 2);
    Shape *figures[] = {&rec, &diam, &rub};
    constexpr size_t count = sizeof(figures) / sizeof(figures[0]);

    std::cout << "Before:\n";
    print_inf(figures, count);
    point_t p = {0.0, 0.0};
    double k = 0.0;
    std::cin >> p.x >> p.y >> k;
    if (!std::cin || k <= 0)
    {
      std::cout << "Invalid input\n";
      return bad_ex;
    }
    scale(figures, count, p, k);
    std::cout << "After:\n";
    print_inf(figures, count);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return bad_ex;
  }
  return good_ex;
}
