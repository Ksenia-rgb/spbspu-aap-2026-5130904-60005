#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/complexquad.hpp"
#include "../common/shapes/composite-shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/xquare.hpp"

namespace cheberiak
{
  void printFigureInfo(const Shape &figure, double &total_area)

  {
    std::cout << "    1)square: " << figure.getArea() << '\n';
    total_area += figure.getArea();
    const auto frame = figure.getFrameRect();
    std::cout << "    2)bounding rectangle:\n";
    std::cout << "    width: " << frame.width << '\n';
    std::cout << "    height: " << frame.height << '\n';
    std::cout << "    coordinates: {" << frame.pos.x << ", " << frame.pos.y << "}\n";
  }

  void getTotalFrameRect(const CompositeShape &figures)

  {
    if (figures.empty())
    {
      return;
    }

    rectangle_t frame = figures.at(0).getFrameRect();
    double x_max = frame.pos.x + frame.width / 2;
    double x_min = frame.pos.x - frame.width / 2;
    double y_max = frame.pos.y + frame.height / 2;
    double y_min = frame.pos.y - frame.height / 2;

    for (size_t i = 1; i < figures.size(); ++i)
    {
      frame = figures.at(i).getFrameRect();
      x_max = std::fmax(x_max, frame.pos.x + frame.width / 2);
      x_min = std::fmin(x_min, frame.pos.x - frame.width / 2);
      y_max = std::fmax(y_max, frame.pos.y + frame.height / 2);
      y_min = std::fmin(y_min, frame.pos.y - frame.height / 2);
    }

    std::cout << "general rectangle:\n";
    std::cout << "    width: " << x_max - x_min << '\n';
    std::cout << "    height: " << y_max - y_min << '\n';
    std::cout << "    coordinates: {" << (x_max + x_min) / 2 << ", " << (y_max + y_min) / 2 << "}\n";
  }

  void printFiguresInfo(const CompositeShape &figures, double &total_area)

  {
    total_area = 0.0;
    for (size_t i = 0; i < figures.size(); ++i)
    {
      std::cout << "Figure " << i + 1 << '\n';
      printFigureInfo(figures.at(i), total_area);
    }
    std::cout << "total square: " << total_area << '\n';
    getTotalFrameRect(figures);
  }

  void scaleAll(CompositeShape &figures, const point_t point, const double k)

  {
    for (size_t i = 0; i < figures.size(); ++i)
    {
      Shape &figure = figures.at(i);
      const auto frame_before = figure.getFrameRect();
      figure.scale(k);
      const auto frame_after = figure.getFrameRect();

      const double dx = point.x - (point.x - frame_before.pos.x) * k - frame_after.pos.x;
      const double dy = point.y - (point.y - frame_before.pos.y) * k - frame_after.pos.y;
      figure.move(dx, dy);
    }
  }

  void demonstrateComposite(const CompositeShape &figures)

  {
    std::cout << "--- Copy and move ---\n";
    CompositeShape copied(figures);
    copied.dropLast();
    std::cout << "Original size: " << figures.size() << '\n';
    std::cout << "Copy size: " << copied.size() << '\n';

    const CompositeShape moved(std::move(copied));
    std::cout << "Moved size: " << moved.size() << '\n';
    std::cout << "Source after move: " << copied.size() << '\n';

    CompositeShape copy_assigned;
    copy_assigned = figures;
    std::cout << "Copy assignment size: " << copy_assigned.size() << '\n';

    CompositeShape move_assigned;
    move_assigned = std::move(copy_assigned);
    std::cout << "Move assignment size: " << move_assigned.size() << '\n';
    std::cout << "Source after move assignment: " << copy_assigned.size() << '\n';

    std::cout << "--- Add, access, remove ---\n";
    CompositeShape test(figures);
    constexpr double RECTANGLE_WIDTH = 4.0;
    constexpr double RECTANGLE_HEIGHT = 3.0;
    constexpr double RECTANGLE_CENTER_X = 2.0;
    constexpr double RECTANGLE_CENTER_Y = 5.0;
    constexpr double XQUARE_SIDE = 2.0;
    test.preappend(Rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, {RECTANGLE_CENTER_X, RECTANGLE_CENTER_Y}));
    test.add(1, Xquare(XQUARE_SIDE, {1.0, 1.0}));
    std::cout << "Size after insertions: " << test.size() << '\n';
    std::cout << "Area at index 1: " << test.get(1).getArea() << '\n';

    const CompositeShape &constant_test = test;
    std::cout << "First area: " << constant_test.first().getArea() << '\n';
    std::cout << "Last area: " << constant_test.last().getArea() << '\n';
    std::cout << "Const at(0): " << constant_test.at(0).getArea() << '\n';
    std::cout << "Const get(0): " << constant_test.get(0).getArea() << '\n';

    test.remove(1);
    test.dropFirst();
    test.dropLast();
    std::cout << "Size after removals: " << test.size() << '\n';
    test.clear();
    std::cout << "Size after clear: " << test.size() << '\n';
    std::cout << "Empty after clear: " << test.empty() << '\n';

    try
    {
      test.at(0);
    }
    catch (const std::out_of_range &e)
    {
      std::cout << "Invalid index: " << e.what() << '\n';
    }
  }

  int main()
  {
    constexpr int SUCCESS = 0;
    constexpr int INPUT_ERROR = 1;
    constexpr int INVALID_ARGUMENT = 2;

    constexpr double RECTANGLE_WIDTH = 4.0;
    constexpr double RECTANGLE_HEIGHT = 3.0;
    constexpr double RECTANGLE_CENTER_X = 2.0;
    constexpr double RECTANGLE_CENTER_Y = 5.0;
    constexpr double XQUARE_SIDE = 2.0;
    constexpr double QUAD_EXTENT = 4.0;

    try
    {
      cheberiak::CompositeShape figures;
      figures.append(cheberiak::Rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, {RECTANGLE_CENTER_X, RECTANGLE_CENTER_Y}));
      figures.append(cheberiak::Xquare(XQUARE_SIDE, {1.0, 1.0}));
      figures.append(
          cheberiak::Complexquad({0.0, 0.0}, {QUAD_EXTENT, QUAD_EXTENT}, {0.0, QUAD_EXTENT}, {QUAD_EXTENT, 0.0}));

      double total_area = 0.0;
      std::cout << "Before scaling:\n";
      cheberiak::printFiguresInfo(figures, total_area);

      double move_x = 0.0;
      double move_y = 0.0;
      double k = 0.0;
      std::cout << "X-coordinate of the scaling point: ";
      std::cin >> move_x;
      std::cout << "Y-coordinate of the scaling point: ";
      std::cin >> move_y;
      std::cout << "Scaling factor: ";
      std::cin >> k;

      if (!std::cin)
      {
        std::cerr << "Invalid input\n";
        return INPUT_ERROR;
      }
      if (k <= 0.0)
      {
        std::cerr << "Invalid scaling factor\n";
        return INVALID_ARGUMENT;
      }

      cheberiak::scaleAll(figures, {move_x, move_y}, k);
      std::cout << "After scaling:\n";
      cheberiak::printFiguresInfo(figures, total_area);
      cheberiak::demonstrateComposite(figures);
    }
    catch (const std::exception &e)
    {
      std::cerr << e.what() << '\n';
      return INVALID_ARGUMENT;
    }

    return SUCCESS;
  }
}
