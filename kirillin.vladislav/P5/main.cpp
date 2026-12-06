#include <cmath>
#include <iostream>
#include <stdexcept>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/ring.hpp"
#include "../common/shapes/rubber.hpp"
#include "../common/shapes/shape.hpp"

using namespace kirillin;

const int ret_ok = 0;
const int ret_data_error = 1;
const double CENTER_DIVISOR = 2.0;

void printStats(const char *title, Shape **shapes, size_t count) {
  if (shapes == nullptr || count == 0) {
    throw std::invalid_argument("Empty shapes array");
  }

  std::cout << title << "\n";

  const rectangle_t first_frame = shapes[0]->getFrameRect();
  double min_x = first_frame.pos.x - first_frame.width / CENTER_DIVISOR;
  double max_x = first_frame.pos.x + first_frame.width / CENTER_DIVISOR;
  double min_y = first_frame.pos.y - first_frame.height / CENTER_DIVISOR;
  double max_y = first_frame.pos.y + first_frame.height / CENTER_DIVISOR;
  double total_area = shapes[0]->getArea();

  std::cout << "  Shape 1:\n"
            << "    Area: " << shapes[0]->getArea() << "\n"
            << "    Frame: Width=" << first_frame.width
            << ", Height=" << first_frame.height << ", Center=("
            << first_frame.pos.x << ", " << first_frame.pos.y << ")\n";

  for (size_t i = 1; i < count; ++i) {
    const Shape *s = shapes[i];
    const double area = s->getArea();
    const rectangle_t frame = s->getFrameRect();
    total_area += area;

    std::cout << "  Shape " << i + 1 << ":\n"
              << "    Area: " << area << "\n"
              << "    Frame: Width=" << frame.width
              << ", Height=" << frame.height << ", Center=(" << frame.pos.x
              << ", " << frame.pos.y << ")\n";

    const double left = frame.pos.x - frame.width / CENTER_DIVISOR;
    const double right = frame.pos.x + frame.width / CENTER_DIVISOR;
    const double bottom = frame.pos.y - frame.height / CENTER_DIVISOR;
    const double top = frame.pos.y + frame.height / CENTER_DIVISOR;

    if (left < min_x)
      min_x = left;
    if (right > max_x)
      max_x = right;
    if (bottom < min_y)
      min_y = bottom;
    if (top > max_y)
      max_y = top;
  }

  const double total_w = max_x - min_x;
  const double total_h = max_y - min_y;
  const double total_cx = min_x + total_w / CENTER_DIVISOR;
  const double total_cy = min_y + total_h / CENTER_DIVISOR;

  std::cout << "  Total Area: " << total_area << "\n"
            << "  Total Frame: Width=" << total_w << ", Height=" << total_h
            << ", Center=(" << total_cx << ", " << total_cy << ")\n\n";
}

int main() {
  const double RECT_WIDTH = 4.0;
  const double RECT_HEIGHT = 2.0;
  const point_t RECT_CENTER = {0.0, 0.0};

  const double RING_INNER_RADIUS = 1.0;
  const double RING_OUTER_RADIUS = 3.0;
  const point_t RING_CENTER = {5.0, 0.0};

  const double RUBBER_LARGE_RADIUS = 4.0;
  const double RUBBER_SMALL_RADIUS = 1.0;
  const point_t RUBBER_LARGE_CENTER = {10.0, 0.0};
  const point_t RUBBER_SMALL_CENTER = {11.0, 1.0};

  const size_t SHAPES_COUNT = 3;

  try {
    Rectangle rect(RECT_CENTER, RECT_WIDTH, RECT_HEIGHT);
    Ring ring(RING_CENTER, RING_INNER_RADIUS, RING_OUTER_RADIUS);
    Rubber rubber(RUBBER_LARGE_CENTER, RUBBER_LARGE_RADIUS, RUBBER_SMALL_CENTER,
                  RUBBER_SMALL_RADIUS);

    Shape *shapes[SHAPES_COUNT] = {&rect, &ring, &rubber};

    double px = 0;
    double py = 0;
    double k = 0;
    std::cout << "Enter anchor point (x y) and scale factor: ";
    if (!(std::cin >> px >> py >> k)) {
      std::cerr << "Error: Invalid input\n";
      return ret_data_error;
    }

    if (k <= 0) {
      std::cerr << "Error: Scale factor must be positive\n";
      return ret_data_error;
    }

    const point_t anchor = {px, py};

    print_stats("Before scaling", shapes, SHAPES_COUNT);

    for (size_t i = 0; i < SHAPES_COUNT; ++i) {
      Shape *s = shapes[i];
      const point_t old_pos = s->getFrameRect().pos;
      s->scale(k);
      const point_t new_pos = s->getFrameRect().pos;

      point_t target_pos;
      target_pos.x = anchor.x + (old_pos.x - anchor.x) * k;
      target_pos.y = anchor.y + (old_pos.y - anchor.y) * k;

      s->move(target_pos.x - new_pos.x, target_pos.y - new_pos.y);
    }

    print_stats("After scaling", shapes, SHAPES_COUNT);

  } catch (const std::invalid_argument &e) {
    std::cerr << "Invalid argument error: " << e.what() << "\n";
    return ret_data_error;
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return ret_data_error;
  }

  return ret_ok;
}
