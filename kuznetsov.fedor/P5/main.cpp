#include <cstddef>
#include <iostream>
#include <shapes/Rectangle.hpp>
#include <shapes/Regular.hpp>
#include <shapes/Xquare.hpp>
#include <shapes/shapes.hpp>
#include <stdexcept>

void allScale(Shape *const *shapes, size_t count, const point_t &where,
              double k) {
  if (k <= 0) {
    throw std::invalid_argument("invalid arg\n");
  }

  for (size_t i = 0; i < count; i++) {
    point_t old_pos = shapes[i]->getFrameRect().pos;
    point_t new_pos{where.x + (old_pos.x - where.x) * k,
                    where.y + (old_pos.y - where.y) * k};

    shapes[i]->scale(k);
    shapes[i]->move(new_pos);
  }
}

rectangle_t frameRectForAll(Shape *const *shapes, size_t count) {
  rectangle_t start_f = shapes[0]->getFrameRect();

  double min_x = start_f.pos.x - start_f.width / 2.0;
  double max_x = start_f.pos.x + start_f.width / 2.0;
  double min_y = start_f.pos.y - start_f.height / 2.0;
  double max_y = start_f.pos.y + start_f.height / 2.0;
  for (size_t i = 1; i < count; i++) {
    rectangle_t rect = shapes[i]->getFrameRect();

    const double left_side = rect.pos.x - rect.width / 2.0;
    const double right_side = rect.pos.x + rect.width / 2.0;
    const double top_side = rect.pos.y + rect.height / 2.0;
    const double low_side = rect.pos.y - rect.height / 2.0;

    if (left_side < min_x) {
      min_x = left_side;
    }
    if (right_side > max_x) {
      max_x = right_side;
    }
    if (top_side > max_y) {
      max_y = top_side;
    }
    if (low_side < min_y) {
      min_y = low_side;
    }
  }

  rectangle_t res = {
      max_x - min_x, max_y - min_y, {(max_x + min_x) / 2, (min_y + max_y) / 2}};

  return res;
}

void deleteData(Shape **shape, size_t count) {
  for (size_t i = 0; i < count; i++) {
    delete shape[i];
  }
}
void printShapes(std::ostream &output, const Shape *const *shapes,
                 size_t count) {
  double sum_area = 0;

  for (size_t i = 0; i < count; i++) {
    const double area = shapes[i]->getArea();
    const rectangle_t rect = shapes[i]->getFrameRect();
    sum_area += area;

    output << "figure num " << i + 1 << " : area =  " << area << "\n"
           << "frameRect width = " << rect.width
           << "; frameRect height = " << rect.height << "\n"
           << "frameRect pos = " << "(" << rect.pos.x << "," << rect.pos.y
           << ")\n";
  }
}

int main() {
  const char err_arg = 1;
  const size_t k_shapes = 3;
  Shape *shapes[k_shapes] = {};
  try {
    shapes[0] = new Rectangle({10.0, 5.0, {0.0, 0.0}});
    shapes[1] = new Xquare(4.0, {1.0, 2.0});
    shapes[2] = new Regular(5.0, {0.0, 0.0}, 3.0);

    std::cout << "START STAT: \n";
    printShapes(std::cout, shapes, k_shapes);

    point_t scale_point = {};
    double input_scale = {};

    if (!(std::cin >> scale_point.x >> scale_point.y >> input_scale)) {
      std::cerr << "uncorrect scale\n";
      deleteData(shapes, k_shapes);
      return err_arg;
    }
    allScale(shapes, k_shapes, scale_point, input_scale);
    std::cout << "allScale:\n";
    printShapes(std::cout, shapes, k_shapes);
  } catch (const std::exception &e) {

    std::cerr << "last catch\n";
    deleteData(shapes, k_shapes);
    return err_arg;
  }
  deleteData(shapes, k_shapes);
  return 0;
}
