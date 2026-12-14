#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>
#include <utility>

#include <shapes/bubble.hpp>
#include <shapes/compound-shape.hpp>
#include <shapes/rectangle.hpp>
#include <shapes/square.hpp>

namespace abdullaeva {
  const int input_error_code = 1;
  const int memory_error_code = 1;

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "x=" << frame.pos.x << " y=" << frame.pos.y;
    std::cout << " width=" << frame.width << " height=" << frame.height;
  }

  rectangle_t getTotalFrame(const CompoundShape &shapes)
  {
    const double half = 0.5;
    const rectangle_t first = shapes.first().getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    for (size_t i = 1; i < shapes.size(); i++) {
      const rectangle_t frame = shapes[i].getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
    }
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  bool isFiniteFrame(const rectangle_t &frame)
  {
    return std::isfinite(frame.width) && std::isfinite(frame.height) && std::isfinite(frame.pos.x)
        && std::isfinite(frame.pos.y);
  }

  bool hasFiniteParams(const CompoundShape &shapes)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < shapes.size(); i++) {
      const double area = shapes[i].getArea();
      if (!std::isfinite(area) || !isFiniteFrame(shapes[i].getFrameRect())) {
        return false;
      }
      total_area += area;
    }
    return std::isfinite(total_area) && (shapes.empty() || isFiniteFrame(getTotalFrame(shapes)));
  }

  void print(const CompoundShape &shapes)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < shapes.size(); i++) {
      const double area = shapes[i].getArea();
      total_area += area;
      std::cout << "shape " << i + 1 << ": area=" << area << " frame: ";
      printFrame(shapes[i].getFrameRect());
      std::cout << "\n";
    }
    std::cout << "total area=" << total_area << "\n";
    if (!shapes.empty()) {
      std::cout << "total frame: ";
      printFrame(getTotalFrame(shapes));
      std::cout << "\n";
    }
  }

  void scaleAbout(CompoundShape &shapes, point_t target, double factor)
  {
    if (!(factor > 0.0)) {
      throw std::invalid_argument("scale factor must be positive");
    }
    for (size_t i = 0; i < shapes.size(); i++) {
      Shape &shape = shapes[i];
      const point_t frame_before = shape.getFrameRect().pos;
      shape.move(target);
      const point_t frame_after = shape.getFrameRect().pos;
      const double shift_x = frame_after.x - frame_before.x;
      const double shift_y = frame_after.y - frame_before.y;
      shape.scale(factor);
      shape.move(-factor * shift_x, -factor * shift_y);
    }
  }

  bool hasExtraInput()
  {
    std::cin >> std::ws;
    return std::cin.peek() != std::istream::traits_type::eof();
  }

  int createShapes(CompoundShape &shapes)
  {
    const point_t big_rect_pos = {5.0, -0.3};
    const double big_rect_width = 10.0;
    const double big_rect_height = 30.0;
    const point_t bubble_center = {-3.0, 4.0};
    const double bubble_radius = 6.0;
    const point_t bubble_pos = {-1.5, 5.0};
    const point_t square_pos = {0.0, 0.0};
    const double square_side = 4.0;
    const point_t small_rect_pos = {1.2, -2.14};
    const double small_rect_width = 5.0;
    const double small_rect_height = 12.25;
    const size_t small_rect_index = 2;
    try {
      shapes.append(Rectangle(big_rect_pos, big_rect_width, big_rect_height));
      shapes.append(Bubble(bubble_center, bubble_radius, bubble_pos));
      shapes.preappend(Square(square_pos, square_side));
      shapes.add(Rectangle(small_rect_pos, small_rect_width, small_rect_height), small_rect_index);
    } catch (const std::bad_alloc &) {
      std::cerr << "error: not enough memory\n";
      return memory_error_code;
    } catch (const std::invalid_argument &error) {
      std::cerr << "error: " << error.what() << "\n";
      return input_error_code;
    }
    return 0;
  }

  int scaleFromInput(CompoundShape &shapes)
  {
    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    if (!(std::cin >> x >> y >> factor)) {
      std::cerr << "error: expected three numbers: x y factor\n";
      return input_error_code;
    }
    if (hasExtraInput()) {
      std::cerr << "error: unexpected data after the input\n";
      return input_error_code;
    }
    try {
      CompoundShape scaled(shapes);
      scaleAbout(scaled, {x, y}, factor);
      if (!hasFiniteParams(scaled)) {
        std::cerr << "error: overflow while scaling\n";
        return input_error_code;
      }
      shapes = std::move(scaled);
    } catch (const std::bad_alloc &) {
      std::cerr << "error: not enough memory\n";
      return memory_error_code;
    } catch (const std::invalid_argument &error) {
      std::cerr << "error: " << error.what() << "\n";
      return input_error_code;
    }
    return 0;
  }
}

int main()
{
  abdullaeva::CompoundShape shapes;
  int result = abdullaeva::createShapes(shapes);
  if (result == 0) {
    std::cout << "before scaling\n";
    abdullaeva::print(shapes);
    result = abdullaeva::scaleFromInput(shapes);
  }
  if (result == 0) {
    std::cout << "after scaling\n";
    abdullaeva::print(shapes);
  }
  return result;
}
