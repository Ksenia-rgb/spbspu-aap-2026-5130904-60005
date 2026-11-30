#include <iostream>
#include <stdexcept>
#include <cmath>

#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/concave.hpp"

using namespace novoydarskiy;

void printShapeInfo(const Shape* shape, const char* name)
{
  rectangle_t fr = shape->getFrameRect();
  std::cout << "  " << name << ":\n";
  std::cout << "    Площадь = " << shape->getArea() << "\n";
  std::cout << "    Ограничивающий прямоугольник: ширина=" << fr.width;
  std::cout << ", высота=" << fr.height << ", центр=(";
  std::cout << fr.pos.x << ", " << fr.pos.y << ")\n";
}

void printAll(Shape* const* shapes, int count)
{
  const char* names[] = {"Rectangle", "Circle", "Concave"};
  double total = 0.0;
  for (int i = 0; i < count; ++i) {
    printShapeInfo(shapes[i], names[i]);
    total += shapes[i]->getArea();
  }
  std::cout << "  Суммарная площадь = " << total << "\n";

  rectangle_t first = shapes[0]->getFrameRect();
  double minX = first.pos.x - first.width / 2.0;
  double maxX = first.pos.x + first.width / 2.0;
  double minY = first.pos.y - first.height / 2.0;
  double maxY = first.pos.y + first.height / 2.0;
  for (int i = 1; i < count; ++i) {
    rectangle_t r = shapes[i]->getFrameRect();
    double lx = r.pos.x - r.width / 2.0;
    double rx = r.pos.x + r.width / 2.0;
    double ly = r.pos.y - r.height / 2.0;
    double ry = r.pos.y + r.height / 2.0;
    if (lx < minX) {
      minX = lx;
    }
    if (rx > maxX) {
      maxX = rx;
    }
    if (ly < minY) {
      minY = ly;
    }
    if (ry > maxY) {
      maxY = ry;
    }
  }
  std::cout << "  Общий ограничивающий прямоугольник: ширина=" << maxX - minX;
  std::cout << ", высота=" << maxY - minY;
  std::cout << ", центр=(" << (minX + maxX) / 2.0 << ", " << (minY + maxY) / 2.0 << ")\n;
}

void scaleAllRelativeTo(Shape* const* shapes, int count, const point_t& p, double factor)
{
  for (int i = 0; i < count; ++i) {
    rectangle_t fr = shapes[i]->getFrameRect();
    point_t c = fr.pos;
    shapes[i]->scale(factor);  
    point_t newC{p.x + (c.x - p.x) * factor, p.y + (c.y - p.y) * factor};
    shapes[i]->move(newC);  
  }
}
int main()
{
  Shape* shapes[3];
  int count = 0;
  shapes[count++] = new Rectangle(1.0, 1.0, 3.0, 2.0);
  shapes[count++] = new Circle(-3.0, 2.0, 0.5);
  shapes[count++] = new Concave(point_t{1.0, 1.0}, point_t{2.0, 4.0}, point_t{8.0, 4.0}, point_t{3.0, 3.0});

  try {
    printAll(shapes, count);

    std::cout << "\nТочка масштабирования (x y): ";
    double px, py;
    if (!(std::cin >> px >> py)) {
      std::cerr << "Не удалось считать точку\n";
      for (int i = 0; i < count; ++i) {
        delete shapes[i];
      }
      return 1;
    }

    std::cout << "Коэффицент масштабирования: ";
    double factor;
    if (!(std::cin >> factor)) {
      std::cerr << "Не удалось считать коэффицент\n";
      for (int i = 0; i < count; ++i) {
        delete shapes[i];
      }
      return 1;
    }
    if (factor <= 0.0) {
      std::cerr << "Коэффицент должен быть больше 0\n";
      for (int i = 0; i < count; ++i) {
        delete shapes[i];
      }
      return 1;
    }

    scaleAllRelativeTo(shapes, count, point_t{px, py}, factor);

    std::cout << "\n";
    printAll(shapes, count);

  } catch (const std::exception& e) {
    std::cerr << "Ошибка: " << e.what() << "\n";
    for (int i = 0; i < count; ++i) {
      delete shapes[i];
    }
    return 1;
  }

  for (int i = 0; i < count; ++i) {
    delete shapes[i];
  }
  return 0;
}
