#include <iostream>
#include <stdexcept>
#include <limits>
#include <ostream>
#include "../common/shapes/base-types.hpp"
#include "../common/shapes/composite-shape.hpp"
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
  rectangle_t getFrameRec(const CompositeShape &composite)
  {
    if (composite.empty())
    {
      throw std::invalid_argument("getFrameRec: composite is empty");
    }
    double min_x = std::numeric_limits< double >::max();
    double max_x = std::numeric_limits< double >::lowest();
    double min_y = std::numeric_limits< double >::max();
    double max_y = std::numeric_limits< double >::lowest();
    for (size_t i = 0; i < composite.size(); i++)
    {
      const rectangle_t rec = composite.get(i).getFrameRect();
      const double x1 = rec.pos.x - rec.width / 2;
      const double x2 = rec.pos.x + rec.width / 2;
      const double y1 = rec.pos.y - rec.height / 2;
      const double y2 = rec.pos.y + rec.height / 2;
      min_x = x1 < min_x ? x1 : min_x;
      max_x = x2 > max_x ? x2 : max_x;
      min_y = y1 < min_y ? y1 : min_y;
      max_y = y2 > max_y ? y2 : max_y;
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
  }
  void printInf(const CompositeShape &composite)
  {
    double sum_area = 0;
    for (size_t i = 0; i < composite.size(); i++)
    {
      const double area = composite.get(i).getArea();
      sum_area += area;
      std::cout << "Figure # " << i + 1 << ": \n";
      std::cout << "Area : " << area << "\n" << composite.get(i).getFrameRect() << "\n";
    }
    std::cout << "Total area = " << sum_area << "\n";
    std::cout << "Total Frame Rectangle : " << getFrameRec(composite) << "\n";
  }
  void scale(CompositeShape &composite, point_t p, double k)
  {
    for (size_t i = 0; i < composite.size(); i++)
    {
      const point_t p1 = composite.get(i).getFrameRect().pos;
      composite.get(i).move(p);
      const point_t p2 = composite.get(i).getFrameRect().pos;
      composite.get(i).scale(k);
      composite.get(i).move((p1.x - p2.x) * k, (p1.y - p2.y) * k);
    }
  }
}
int main()
{
  yasko::CompositeShape composite;
  const double rect_x = 1.0;
  const double rect_y = 1.0;
  const double rect_widht = 6.0;
  const double rect_height = 8.0;
  const double diam_x = 7.0;
  const double diam_y = 7.0;
  const double diam_vert_diag = 4.0;
  const double diam_horizont_diag = 3.0;
  const double rub_big_x = 2.0;
  const double rub_big_y = 1.0;
  const double rub_big_r = 9.0;
  const double rub_small_x = 3.0;
  const double rub_small_y = 1.0;
  const double rub_small_r = 7.0;
  try
  {
    composite.append(yasko::Rectangle({rect_x, rect_y}, rect_widht, rect_height));
    composite.append(yasko::Diamond({diam_x, diam_y}, diam_vert_diag, diam_horizont_diag));
    composite.append(yasko::Rubber({rub_big_x, rub_big_y}, rub_big_r, {rub_small_x, rub_small_y}, rub_small_r));
    yasko::printInf(composite);
    yasko::point_t p = {0.0, 0.0};
    double k = 0.0;
    std::cin >> p.x >> p.y >> k;
    if (!std::cin || k <= 0)
    {
      std::cerr << "Invalid input\n";
      return yasko::bad_ex;
    }
    yasko::scale(composite, p, k);
    std::cout << "After scaling: \n";
    yasko::printInf(composite);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return yasko::bad_ex;
  }
  return yasko::good_ex;
}
