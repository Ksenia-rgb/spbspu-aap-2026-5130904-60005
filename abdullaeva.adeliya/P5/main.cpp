#include <algorithm>
#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>

#include "../common/shapes/bubble.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/square.hpp"

namespace abdullaeva {
  const int input_error_code = 1;
  const int memory_error_code = 1;
  const size_t shapes_count = 4;

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "x=" << frame.pos.x << " y=" << frame.pos.y;
    std::cout << " width=" << frame.width << " height=" << frame.height;
  }

  rectangle_t getTotalFrame(const Shape *const *shapes, size_t shapes_len)
  {
    const double half = 0.5;
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    for (size_t i = 1; i < shapes_len; i++) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
    }
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  void print(const Shape *const *shapes, size_t shapes_len)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < shapes_len; i++) {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "shape " << i + 1 << ": area=" << area << " frame: ";
      printFrame(shapes[i]->getFrameRect());
      std::cout << "\n";
    }
    std::cout << "total area=" << total_area << "\n";
    std::cout << "total frame: ";
    printFrame(getTotalFrame(shapes, shapes_len));
    std::cout << "\n";
  }

  void scaleAbout(Shape *const *shapes, size_t shapes_len, point_t target, double factor)
  {
    if (!(factor > 0.0)) {
      throw std::invalid_argument("scale factor must be positive");
    }
    for (size_t i = 0; i < shapes_len; i++) {
      Shape *shape = shapes[i];
      const point_t frame_before = shape->getFrameRect().pos;
      shape->move(target);
      const point_t frame_after = shape->getFrameRect().pos;
      const double shift_x = frame_after.x - frame_before.x;
      const double shift_y = frame_after.y - frame_before.y;
      shape->scale(factor);
      shape->move(-factor * shift_x, -factor * shift_y);
    }
  }

  bool hasExtraInput()
  {
    std::cin >> std::ws;
    return std::cin.peek() != std::istream::traits_type::eof();
  }

  void freeShapes(Shape *const *shapes, size_t shapes_len)
  {
    for (size_t i = 0; i < shapes_len; i++) {
      delete shapes[i];
    }
  }

  int createShapes(Shape **shapes)
  {
    const point_t big_rect_pos = {5.0, -0.3};
    const double big_rect_width = 10.0;
    const double big_rect_height = 30.0;
    const point_t small_rect_pos = {1.2, -2.14};
    const double small_rect_width = 5.0;
    const double small_rect_height = 12.25;
    const point_t bubble_center = {-3.0, 4.0};
    const double bubble_radius = 6.0;
    const point_t bubble_pos = {-1.5, 5.0};
    const point_t square_pos = {0.0, 0.0};
    const double square_side = 4.0;
    try {
      shapes[0] = new Rectangle(big_rect_pos, big_rect_width, big_rect_height);
      shapes[1] = new Rectangle(small_rect_pos, small_rect_width, small_rect_height);
      shapes[2] = new Bubble(bubble_center, bubble_radius, bubble_pos);
      shapes[3] = new Square(square_pos, square_side);
    } catch (const std::bad_alloc &) {
      std::cerr << "error: not enough memory\n";
      return memory_error_code;
    } catch (const std::invalid_argument &error) {
      std::cerr << "error: " << error.what() << "\n";
      return input_error_code;
    }
    return 0;
  }

  int scaleFromInput(Shape *const *shapes, size_t shapes_len)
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
      scaleAbout(shapes, shapes_len, {x, y}, factor);
    } catch (const std::invalid_argument &error) {
      std::cerr << "error: " << error.what() << "\n";
      return input_error_code;
    }
    return 0;
  }
}

int main()
{
  abdullaeva::Shape *shapes[abdullaeva::shapes_count] = {};
  int result = abdullaeva::createShapes(shapes);
  if (result == 0) {
    std::cout << "before scaling\n";
    abdullaeva::print(shapes, abdullaeva::shapes_count);
    result = abdullaeva::scaleFromInput(shapes, abdullaeva::shapes_count);
  }
  if (result == 0) {
    std::cout << "after scaling\n";
    abdullaeva::print(shapes, abdullaeva::shapes_count);
  }
  abdullaeva::freeShapes(shapes, abdullaeva::shapes_count);
  return result;
}
