#include <ctime>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cstddef>

#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/concave.hpp"

namespace novoydarskiy
{
  constexpr double RECTANGLE_X = 1.0;
  constexpr double RECTANGLE_Y = 1.0;
  constexpr double RECTANGLE_WIDTH = 3.0;
  constexpr double RECTANGLE_HEIGHT = 2.0;

  constexpr double CIRCLE_X = -3.0;
  constexpr double CIRCLE_Y = 2.0;
  constexpr double CIRCLE_RADIUS = 0.5;

  constexpr double CONCAVE_X1 = 1.0;
  constexpr double CONCAVE_Y1 = 2.0;
  constexpr double CONCAVE_X2 = 5.0;
  constexpr double CONCAVE_Y2 = 4.0;
  constexpr double CONCAVE_X3 = 5.0;
  constexpr double CONCAVE_Y3 = 6.0;
  constexpr double CONCAVE_X4 = 7.0;
  constexpr double CONCAVE_Y4 = 3.0;

  constexpr int SHAPE_COUNT = 3;

  void printShapeInfo(const Shape* shape, const char* name)
  {
    const rectangle_t fr = shape->getFrameRect();
    std::cout << "  " << name << ":\n";
    std::cout << "    Площадь = " << shape->getArea() << "\n";
    std::cout << "    Ограничивающий прямоугольник: ширина=" << fr.width;
    std::cout << ", высота=" << fr.height << ", центр=(";
    std::cout << fr.pos.x << ", " << fr.pos.y << ")\n";
  }

  void printAll(Shape* const* shapes, std::size_t count)
  {
    const char* const names[] = {"Rectangle", "Circle", "Concave"};
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      printShapeInfo(shapes[i], names[i]);
      total += shapes[i]->getArea();
    }
    std::cout << "  Суммарная площадь = " << total << "\n";

    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / DIVISOR_TWO;
    double max_x = first.pos.x + first.width / DIVISOR_TWO;
    double min_y = first.pos.y - first.height / DIVISOR_TWO;
    double max_y = first.pos.y + first.height / DIVISOR_TWO;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      const double lx = r.pos.x - r.width / DIVISOR_TWO;
      const double rx = r.pos.x + r.width / DIVISOR_TWO;
      const double ly = r.pos.y - r.height / DIVISOR_TWO;
      const double ry = r.pos.y + r.height / DIVISOR_TWO;
      if (lx < min_x)
      {
        min_x = lx;
      }
      if (rx > max_x)
      {
        max_x = rx;
      }
      if (ly < min_y)
      {
        min_y = ly;
      }
      if (ry > max_y)
      {
        max_y = ry;
      }
    }
    std::cout << "  Общий ограничивающий прямоугольник: ширина=" << max_x - min_x;
    std::cout << ", высота=" << max_y - min_y;
    std::cout << ", центр=(" << (min_x + max_x) / DIVISOR_TWO << ", " << (min_y + max_y) / DIVISOR_TWO << ")\n";
  }

  void scaleAllRelativeTo(Shape* const* shapes, std::size_t count, const point_t& p, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t fr = shapes[i]->getFrameRect();
      const point_t c = fr.pos;
      shapes[i]->scale(factor);
      const point_t new_c{p.x + (c.x - p.x) * factor, p.y + (c.y - p.y) * factor};
      shapes[i]->move(new_c);
    }
  }
}

using namespace novoydarskiy;

int main()
{
  Shape* shapes[SHAPE_COUNT];
  std::size_t count = 0;
  shapes[count++] = new Rectangle(RECTANGLE_X, RECTANGLE_Y, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
  shapes[count++] = new Circle(CIRCLE_X, CIRCLE_Y, CIRCLE_RADIUS);
  const point_t p1{CONCAVE_X1, CONCAVE_Y1};
  const point_t p2{CONCAVE_X2, CONCAVE_Y2};
  const point_t p3{CONCAVE_X3, CONCAVE_Y3};
  const point_t p4{CONCAVE_X4, CONCAVE_Y4};
  shapes[count++] = new Concave(p1, p2, p3, p4);

  try
  {
    printAll(shapes, count);
    std::cout << "\nТочка масштабирования (x y): ";
    double px = 0.0, py = 0.0;
    if (!(std::cin >> px >> py))
    {
      throw std::runtime_error("Не удалось считать точку");
    }

    std::cout << "Коэффицент масштабирования: ";
    double factor = 0.0;
    if (!(std::cin >> factor))
    {
      throw std::runtime_error("Не удалось считать коэффицент");
    }
    if (!(factor > 0.0))
    {
      throw std::runtime_error("Коэффицент должен быть больше 0");
    }

    scaleAllRelativeTo(shapes, count, point_t{px, py}, factor);

    std::cout << "\n";
    printAll(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Ошибка: " << e.what() << "\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  return 0;
}
