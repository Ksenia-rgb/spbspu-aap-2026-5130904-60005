#include <cmath>
#include <iostream>
#include <stdexcept>

#include "../common/circle.hpp"
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"

using namespace novoydarskiy;

namespace {
  constexpr double RECTANGLE_X = 1.0;
  constexpr double RECTANGLE_Y = 1.0;
  constexpr double RECTANGLE_WIDTH = 3.0;
  constexpr double RECTANGLE_HEIGHT = 2.0;

  constexpr double CIRCLE_X = -3.0;
  constexpr double CIRCLE_Y = 2.0;
  constexpr double CIRCLE_RADIUS = 0.5;

  constexpr int SHAPE_COUNT = 3;

  void printShapeInfo(const Shape *shape, const char *name)
  {
    const rectangle_t fr = shape->getFrameRect();
    std::cout << "  " << name << ":\n";
    std::cout << "    Площадь = " << shape->getArea() << "\n";
    std::cout << "    Ограничивающий прямоугольник: ширина=" << fr.width;
    std::cout << ", высота=" << fr.height << ", центр=(";
    std::cout << fr.pos.x << ", " << fr.pos.y << ")\n";
  }

  void printAll(Shape *const *shapes, int count)
  {
    const char *const names[] = {"Rectangle", "Circle", "Concave"};
    double total = 0.0;
    for (int i = 0; i < count; ++i) {
      printShapeInfo(shapes[i], names[i]);
      total += shapes[i]->getArea();
    }
    std::cout << "  Суммарная площадь = " << total << "\n";

    const rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;
    for (int i = 1; i < count; ++i) {
      const rectangle_t r = shapes[i]->getFrameRect();
      const double lx = r.pos.x - r.width / 2.0;
      const double rx = r.pos.x + r.width / 2.0;
      const double ly = r.pos.y - r.height / 2.0;
      const double ry = r.pos.y + r.height / 2.0;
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
    std::cout << ", центр=(" << (minX + maxX) / 2.0 << ", " << (minY + maxY) / 2.0 << ")\n";
  }

  void scaleAllRelativeTo(Shape *const *shapes, int count, const point_t &p, double factor)
  {
    for (int i = 0; i < count; ++i) {
      const rectangle_t fr = shapes[i]->getFrameRect();
      const point_t c = fr.pos;
      shapes[i]->scale(factor);
      const point_t newC{p.x + (c.x - p.x) * factor, p.y + (c.y - p.y) * factor};
      shapes[i]->move(newC);
    }
  }

  int main()
  {
    Shape *shapes[SHAPE_COUNT];
    int count = 0;
    shapes[count++] = new Rectangle(RECTANGLE_X, RECTANGLE_Y, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
    shapes[count++] = new Circle(CIRCLE_X, CIRCLE_Y, CIRCLE_RADIUS);
    shapes[count++] = new Concave(point_t{1.0, 1.0}, point_t{2.0, 4.0}, point_t{8.0, 4.0}, point_t{3.0, 3.0});

    try {
      printAll(shapes, count);
      std::cout << "\nТочка масштабирования (x y): ";
      double px, py;
      if (!(std::cin >> px >> py)) {
        throw std::runtime_error("Не удалось считать точку");
      }

      std::cout << "Коэффицент масштабирования: ";
      double factor;
      if (!(std::cin >> factor)) {
        throw std::runtime_error("Не удалось считать коэффицент");
      }
      if (!(factor > 0.0)) {
        throw std::runtime_error("Коэффицент должен быть больше 0");
      }

      scaleAllRelativeTo(shapes, count, point_t{px, py}, factor);

      std::cout << "\n";
      printAll(shapes, count);
    } catch (const std::exception &e) {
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
