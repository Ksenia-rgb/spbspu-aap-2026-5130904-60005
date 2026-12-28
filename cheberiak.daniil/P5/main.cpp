#include <iostream>
#include <cmath>
#include <stdexcept>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/xquare.hpp"
#include "../common/shapes/complexquad.hpp"

namespace cheberiak
{
  void printFigureInfo(const Shape& figure, double& total_area)
  {
    std::cout << "    1)square: " << figure.getArea() << std::endl;
    total_area += figure.getArea();
    const auto total_frame = figure.getFrameRect();
    std::cout << "    2)bounding rectangle: " << std::endl;
    std::cout << "    bounding rectangle`s width: " << total_frame.width << std::endl;
    std::cout << "    bounding rectangle`s height: " << total_frame.height << std::endl;
    std::cout << "    bounding rectangle`s coordinates: {" << total_frame.pos.x << ", " << total_frame.pos.y << "}"
              << std::endl;
  }

  void getTotalFrameRect(Shape* figures[], const size_t count)
  {
    rectangle_t frame = figures[0]->getFrameRect();
    double x_max = frame.pos.x + frame.width / 2;
    double x_min = frame.pos.x - frame.width / 2;
    double y_max = frame.pos.y + frame.height / 2;
    double y_min = frame.pos.y - frame.height / 2;
    for (size_t i = 1; i < count; i++)
    {
      frame = figures[i]->getFrameRect();
      x_max = fmax(x_max, frame.pos.x + frame.width / 2);
      x_min = fmin(x_min, frame.pos.x - frame.width / 2);
      y_max = fmax(y_max, frame.pos.y + frame.height / 2);
      y_min = fmin(y_min, frame.pos.y - frame.height / 2);
    }
    const double total_frame_rect_x = x_max - x_min;
    const double total_frame_rect_y = y_max - y_min;
    std::cout << "general rectangle: " << std::endl;
    std::cout << "    general rectangle's width: " << total_frame_rect_x << std::endl;
    std::cout << "    general rectangle's height: " << total_frame_rect_y << std::endl;
    std::cout << "    general rectangle's height coordinates: {" << (x_max + x_min) / 2 << ", " << (y_max + y_min) / 2
              << "}" << std::endl;
  }

  void printFiguresInfo(Shape* figures[], double& total_area, const size_t count)
  {
    total_area = 0.0;
    const char* const names[] = {"Rectangle", "Xquare", "Complexquad"};
    for (size_t i = 0; i < count; i++)
    {
      std::cout << "" << names[i] << std::endl;
      printFigureInfo(*figures[i], total_area);
    }
    std::cout << "total square: " << total_area << std::endl;
    getTotalFrameRect(figures, count);
  }

  void scaleAll(Shape* figures[], const size_t count, const point_t point, const double k)
  {
    for (size_t i = 0; i < count; i++)
    {
      const auto frame_before = figures[i]->getFrameRect();
      figures[i]->scale(k);
      const auto frame_after = figures[i]->getFrameRect();
      const double dx = point.x - (point.x - frame_before.pos.x) * k - frame_after.pos.x;
      const double dy = point.y - (point.y - frame_before.pos.y) * k - frame_after.pos.y;
      figures[i]->move(dx, dy);
    }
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

  cheberiak::Rectangle rect(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, {RECTANGLE_CENTER_X, RECTANGLE_CENTER_Y});
  cheberiak::Xquare square(XQUARE_SIDE, {1.0, 1.0});
  cheberiak::Complexquad quad({0.0, 0.0}, {QUAD_EXTENT, QUAD_EXTENT}, {0.0, QUAD_EXTENT}, {QUAD_EXTENT, 0.0});
  cheberiak::Shape* figures[] = {&rect, &square, &quad};
  constexpr size_t count_figures = 3;
  double total_area = 0.0;
  try
  {
    cheberiak::printFiguresInfo(figures, total_area, count_figures);
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << '\n';
    return INVALID_ARGUMENT;
  }
  std::cout << "------------------------------------------------------------" << std::endl;
  double move_x = 0.0;
  double move_y = 0.0;
  double k = 0.0;
  std::cout << "X-coordinate of the scaling point: ";
  std::cin >> move_x;
  std::cout << "Y-coordinate of the scaling point: ";
  std::cin >> move_y;
  std::cout << "Scaling factor: ";
  std::cin >> k;
  if (std::cin.fail())
  {
    std::cerr << "Invalid input\n";
    return INPUT_ERROR;
  }
  try
  {
    cheberiak::scaleAll(figures, count_figures, {move_x, move_y}, k);
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << '\n';
    return INPUT_ERROR;
  }
  try
  {
    cheberiak::printFiguresInfo(figures, total_area, count_figures);
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << '\n';
    return INVALID_ARGUMENT;
  }
  return SUCCESS;
}
