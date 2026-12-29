#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cstddef>

#include "../common/composite-shape.hpp"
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
  constexpr double CIRCLE_X2 = 10.0;
  constexpr double CIRCLE_Y2 = 10.0;
  constexpr double CIRCLE_RADIUS2 = 1.0;

  constexpr double CONCAVE_X1 = 1.0;
  constexpr double CONCAVE_Y1 = 2.0;
  constexpr double CONCAVE_X2 = 5.0;
  constexpr double CONCAVE_Y2 = 4.0;
  constexpr double CONCAVE_X3 = 5.0;
  constexpr double CONCAVE_Y3 = 6.0;
  constexpr double CONCAVE_X4 = 7.0;
  constexpr double CONCAVE_Y4 = 3.0;

  constexpr double SCALING_FACTOR = 2.0;
  constexpr double ORIGIN = 0.0;
}

using namespace novoydarskiy;

void printInfo(const char* name, const Shape& shape)
{
  const rectangle_t fr = shape.getFrameRect();
  std::cout << "  " << name << ":\n";
  std::cout << "    Площадь = " << shape.getArea() << "\n";
  std::cout << "    Ограничивающий прямоугольник: ширина =" << fr.width;
  std::cout << " высота =" << fr.height;
  std::cout << " центр = (" << fr.pos.x << ", " << fr.pos.y << ")\n";
}

void scaleAllRelativeTo(CompositeShape& composite, const point_t& p, double factor)
{
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    Shape& shape = composite.at(i);
    const rectangle_t fr = shape.getFrameRect();
    const point_t c = fr.pos;
    shape.scale(factor);
    const point_t new_c{p.x + (c.x - p.x) * factor, p.y + (c.y - p.y) * factor};
    shape.move(new_c);
  }
}

int main()
{
  try
  {
    CompositeShape composite;
    composite.append(Rectangle(RECTANGLE_X, RECTANGLE_Y, RECTANGLE_WIDTH, RECTANGLE_HEIGHT));
    composite.append(Circle(CIRCLE_X, CIRCLE_Y, CIRCLE_RADIUS));
    const point_t p1{CONCAVE_X1, CONCAVE_Y1};
    const point_t p2{CONCAVE_X2, CONCAVE_Y2};
    const point_t p3{CONCAVE_X3, CONCAVE_Y3};
    const point_t p4{CONCAVE_X4, CONCAVE_Y4};
    composite.append(Concave(p1, p2, p3, p4));

    std::cout << "=== Составная фигура (3 элемента) ===\n";
    printInfo("CompositeShape", composite);
    std::cout << "  size = " << composite.size() << "\n";

    std::cout << "\n=== Первая и последняя ===\n";
    printInfo("first", composite.first());
    printInfo("last", composite.last());

    std::cout << "\n=== Копирование (копия через clone) ===\n";
    CompositeShape copy = composite;
    copy.scale(SCALING_FACTOR);
    printInfo("копия после скалирования(2)", copy);
    printInfo("оригинал", composite);

    std::cout << "\n=== Вставка в начало ===\n";
    composite.preappend(Circle(CIRCLE_X2, CIRCLE_Y2, CIRCLE_RADIUS2));
    std::cout << "  size = " << composite.size() << "\n";
    printInfo("new first", composite.first());

    std::cout << "\n=== Перемещение всей фигуры в начало координат ===\n";
    composite.move({ORIGIN, ORIGIN});
    printInfo("CompositeShape", composite);

    std::cout << "\n=== Масштабирование относительно точки (как в P5) ===\n";
    std::cout << "Точка масштабирования (x y): ";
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

    scaleAllRelativeTo(composite, point_t{px, py}, factor);
    printInfo("CompositeShape после масштабирования", composite);

    std::cout << "\n=== Удаление последнего ===\n";
    composite.dropLast();
    printInfo("CompositeShape", composite);

    std::cout << "\n=== Очистка ===\n";
    composite.clear();
    std::cout << " empty = " << (composite.empty() ? "true" : "false") << "\n";
  }
  catch (const std::exception& e)
  {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
