#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/composite-shape.hpp"
#include "../common/constants.hpp"
#include "../common/diamond.hpp"
#include "../common/polymorphic-composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"

namespace laptev
{
  namespace constants
  {
    constexpr double rectangle_width = 8.0;
    constexpr double rectangle_height = 4.0;

    constexpr double circle_radius = 3.0;
    constexpr double circle_x = 6.0;
    constexpr double circle_y = 6.0;

    constexpr double diamond_horizontal = 4.0;
    constexpr double diamond_vertical = 8.0;
    constexpr double diamond_x = -6.0;
    constexpr double diamond_y = 2.0;

    constexpr double outer_circle_radius = 2.0;
    constexpr double outer_circle_x = -3.0;
    constexpr double outer_circle_y = -6.0;

    constexpr double outer_diamond_horizontal = 6.0;
    constexpr double outer_diamond_vertical = 4.0;
    constexpr double outer_diamond_x = 0.0;
    constexpr double outer_diamond_y = -8.0;

    constexpr double inner_rectangle_width = 2.0;
    constexpr double inner_rectangle_height = 2.0;
    constexpr double inner_rectangle_x = 10.0;
    constexpr double inner_rectangle_y = -3.0;

    constexpr double inner_circle_radius = 1.0;
    constexpr double inner_circle_x = 12.0;
    constexpr double inner_circle_y = -3.0;
  }

  namespace
  {
    CompositeShape buildComposite()
    {
      PolymorphicCompositeShape* const inner = new PolymorphicCompositeShape;
      inner->append(new Rectangle(constants::inner_rectangle_width, constants::inner_rectangle_height,
          {constants::inner_rectangle_x, constants::inner_rectangle_y}));
      inner->append(new Circle(constants::inner_circle_radius, {constants::inner_circle_x, constants::inner_circle_y}));

      CompositeShape outer_parts;
      outer_parts.append(
          new Circle(constants::outer_circle_radius, {constants::outer_circle_x, constants::outer_circle_y}));
      outer_parts.append(new Diamond(constants::outer_diamond_horizontal, constants::outer_diamond_vertical,
          {constants::outer_diamond_x, constants::outer_diamond_y}));
      outer_parts.append(inner);

      CompositeShape composite;
      composite.append(new Rectangle(constants::rectangle_width, constants::rectangle_height, {0.0, 0.0}));
      composite.append(new Circle(constants::circle_radius, {constants::circle_x, constants::circle_y}));
      composite.append(new Diamond(
          constants::diamond_horizontal, constants::diamond_vertical, {constants::diamond_x, constants::diamond_y}));
      composite.append(new PolymorphicCompositeShape(static_cast< CompositeShape&& >(outer_parts)));

      return composite;
    }

    void scaleAllShapesRelativeToPoint(CompositeShape& shapes, const point_t& center, double k)
    {
      for (std::size_t i = 0; i < shapes.size(); ++i)
      {
        scaleShapeRelativeToPoint(shapes.at(i), center, k);
      }
    }

    void printCompositeInfo(const CompositeShape& composite, const char* const* names)
    {
      for (std::size_t i = 0; i < composite.size(); ++i)
      {
        printShapeInfo(names[i], composite.get(i));
      }

      printTotalInfo(composite.getArea(), composite.getFrameRect());
    }

    void demonstrateCompositeInterface(const CompositeShape& source)
    {
      std::cout << "=== COMPOSITE INTERFACE DEMO ===\n";

      CompositeShape work(source);
      work.preappend(source.last().clone());
      work.add(1, source.first().clone());
      work.append(source);
      std::cout << "size after preappend, add and append: " << work.size() << '\n';

      Shape* const shared = source.first().clone();
      work.append(shared);
      std::cout << "duplicates eliminated by merge: " << work.merge(shared) << '\n';

      CompositeShape donor(source);
      work.append(static_cast< CompositeShape&& >(donor));
      std::cout << "size after appending a moved composite: " << work.size() << '\n';

      const CompositeShape& frozen = work;
      const CompositeShape extended = frozen.append(source);
      std::cout << "const append: original size " << work.size() << ", new composite size " << extended.size() << '\n';

      CompositeShape moved(static_cast< CompositeShape&& >(work));
      CompositeShape assigned;
      assigned = moved;
      work = static_cast< CompositeShape&& >(moved);
      std::cout << "size after copy and move assignment: " << assigned.size() << " " << work.size() << '\n';

      work.remove(1);
      work.dropFirst();
      work.dropLast();
      std::cout << "size after remove, dropFirst and dropLast: " << work.size() << '\n';

      try
      {
        work.at(work.size());
      }
      catch (const std::out_of_range& error)
      {
        std::cout << "at(size()) throws std::out_of_range: " << error.what() << '\n';
      }

      work.clear();
      std::cout << "empty after clear: " << std::boolalpha << work.empty() << '\n';

      const PolymorphicCompositeShape snapshot(source);
      std::cout << "polymorphic copy of the composite: size " << snapshot.size() << ", area " << snapshot.getArea()
                << '\n';
    }
  }
}

int main()
{
  try
  {
    laptev::CompositeShape composite = laptev::buildComposite();

    const char* const names[] = {"Rectangle", "Circle", "Diamond", "Composite (circle, diamond, composite)"};

    std::cout << "=== BEFORE SCALING ===\n";
    laptev::printCompositeInfo(composite, names);

    laptev::point_t scale_point{0.0, 0.0};
    double k = 0.0;

    if (!laptev::inputScalingParameters(scale_point, k))
    {
      return laptev::constants::error_code;
    }

    laptev::scaleAllShapesRelativeToPoint(composite, scale_point, k);

    std::cout << "\n=== AFTER SCALING ===\n";
    laptev::printCompositeInfo(composite, names);

    laptev::demonstrateCompositeInterface(composite);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return laptev::constants::error_code;
  }

  return 0;
}
