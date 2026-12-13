#include <iostream>
#include <stdexcept>
#include <cmath>
#include "../common/composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/concave.hpp"

using namespace novoydarskiy;

void printInfo(const char* name, const Shape& shape)
{
  const rectangle_t fr = shape.getFrameRect();
  std::cout << "  " << name << ":\n";
  std::cout << "    Площадь = " << shape.getArea() << "\n";
  std::cout << "    FrameRect: w=" << fr.width
            << " h=" << fr.height
            << " центр=(" << fr.pos.x << ", " << fr.pos.y << ")\n";
}

int main()
{
  try
  {
    CompositeShape composite;
    composite.append(Rectangle(1.0, 1.0, 3.0, 2.0));
    composite.append(Circle(-3.0, 2.0, 0.5));
    composite.append(Concave({1.0, 2.0}, {5.0, 4.0}, {5.0, 6.0}, {7.0, 3.0}));

    std::cout << "=== Составная фигура (3 элемента) ===\n";
    printInfo("CompositeShape", composite);
    std::cout << "  size = " << composite.size() << "\n";

    std::cout << "\n=== Первая и последняя ===\n";
    printInfo("first", composite.first());
    printInfo("last", composite.last());

    std::cout << "\n=== Копирование (глубокая копия через clone) ===\n";
    CompositeShape copy = composite;
    copy.scale(2.0);
    printInfo("copy after scale(2)", copy);
    printInfo("original unchanged", composite);

    std::cout << "\n=== Вставка в начало ===\n";
    composite.preappend(Circle(10.0, 10.0, 1.0));
    std::cout << "  size = " << composite.size() << "\n";
    printInfo("new first", composite.first());

    std::cout << "\n=== Перемещение всей фигуры ===\n";
    composite.move({0.0, 0.0});
    printInfo("CompositeShape", composite);

    std::cout << "\n=== Удаление последнего ===\n";
    composite.dropLast();
    printInfo("CompositeShape", composite);

    std::cout << "\n=== Очистка ===\n";
    composite.clear();
    std::cout << "  empty = " << (composite.empty() ? "true" : "false") << "\n";
  }
  catch (const std::exception& e)
  {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
