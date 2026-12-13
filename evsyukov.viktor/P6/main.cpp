#include "../common/shapes/circle.hpp"
#include "../common/shapes/concave.hpp"
#include "../common/shapes/rectangle.hpp"
#include "include/composite.hpp"
#include <iostream>
#include <stdexcept>

namespace evsyukov {
  namespace {
    constexpr int k_error = 1;
    constexpr size_t k_first_index = 0;
    constexpr size_t k_insert_index = 1;
    constexpr size_t k_bad_index = 100;
    constexpr double k_zero = 0.0;

    constexpr point_t k_rect_pos = {2.0, 2.0};
    constexpr double k_rect_width = 4.0;
    constexpr double k_rect_height = 2.0;

    constexpr point_t k_circle_pos = {-3.0, 1.0};
    constexpr double k_circle_radius = 1.5;

    constexpr point_t k_concave_a = {0.0, 0.0};
    constexpr point_t k_concave_b = {6.0, 0.0};
    constexpr point_t k_concave_c = {3.0, 6.0};
    constexpr point_t k_concave_d = {3.0, 2.0};

    void isoScale(Shape &shape, const point_t &center, const double k)
    {
      const point_t before = shape.getFrameRect().pos;
      shape.move(center);
      const point_t after = shape.getFrameRect().pos;
      shape.scale(k);
      shape.move(k * (before.x - after.x), k * (before.y - after.y));
    }

    void printFrame(const rectangle_t &frame)
    {
      std::cout << "frame: width=" << frame.width << " height=" << frame.height << " pos=(" << frame.pos.x << ", "
                << frame.pos.y << ")\n";
    }

    void printShapes(const CompositeShape &composite)
    {
      for (size_t i = k_first_index; i < composite.size(); ++i) {
        std::cout << "shape " << i << ": area=" << composite.get(i).getArea() << "\n";
        printFrame(composite.get(i).getFrameRect());
      }
      std::cout << "total area: " << composite.getArea() << "\n";
      std::cout << "total ";
      printFrame(composite.getFrameRect());
    }

    int main()
    {
      using namespace evsyukov;

      const Rectangle rectangle(k_rect_pos, k_rect_width, k_rect_height);
      const Circle circle(k_circle_pos, k_circle_radius);
      const Concave concave(k_concave_a, k_concave_b, k_concave_c, k_concave_d);

      CompositeShape composite;
      std::cout << "empty: " << composite.empty() << " area: " << composite.getArea() << "\n";

      composite.append(rectangle);
      composite.preappend(circle);
      composite.add(k_insert_index, concave);

      std::cout << "size: " << composite.size() << " empty: " << composite.empty() << "\n";
      std::cout << "first area: " << composite.first().getArea() << "\n";
      std::cout << "last area: " << composite.last().getArea() << "\n";
      std::cout << "at(1) area: " << composite.at(k_insert_index).getArea() << "\n";

      CompositeShape copy(composite);
      copy.remove(k_first_index);
      copy.dropFirst();
      copy.dropLast();
      std::cout << "copy size after removals: " << copy.size() << "\n";

      copy = composite;
      CompositeShape moved(static_cast< CompositeShape && >(copy));
      CompositeShape target;
      target = static_cast< CompositeShape && >(moved);
      composite.append(target);
      target.clear();
      std::cout << "cleared size: " << target.size() << "\n";

      try {
        composite.at(k_bad_index);
      } catch (const std::out_of_range &e) {
        std::cout << e.what() << "\n";
      }

      point_t center = {k_zero, k_zero};
      double factor = k_zero;
      if (!(std::cin >> center.x >> center.y >> factor)) {
        std::cerr << "Error: invalid input, expected: x y k\n";
        return k_error;
      }
      if (factor <= k_zero) {
        std::cerr << "Error: scale factor must be positive\n";
        return k_error;
      }

      std::cout << "--- before ---\n";
      printShapes(composite);
      try {
        isoScale(composite, center, factor);
      } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return k_error;
      }
      std::cout << "--- after ---\n";
      printShapes(composite);

      return 0;
    }
