#include <geometry.hpp>
#include <demo.hpp>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace eliseev
{
  const char* figureName(std::size_t index)
  {
    const char* const names[] = {"Rectangle", "Ellipse", "Regular"};
    return index < 3 ? names[index] : "Shape";
  }

  rectangle_t joinFrames(const rectangle_t& first, const rectangle_t& second)
  {
    const double left = std::fmin(first.pos.x - first.width / TWO, second.pos.x - second.width / TWO);
    const double right = std::fmax(first.pos.x + first.width / TWO, second.pos.x + second.width / TWO);
    const double bottom = std::fmin(first.pos.y - first.height / TWO, second.pos.y - second.height / TWO);
    const double top = std::fmax(first.pos.y + first.height / TWO, second.pos.y + second.height / TWO);
    return {right - left, top - bottom, {(left + right) / TWO, (bottom + top) / TWO}};
  }

  void scaleShape(Shape& shape, const point_t& center, double k)
  {
    if (k <= 0.0 || !std::isfinite(k) || !std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Invalid scale parameters");
    }
    if (k == 1.0)
    {
      return;
    }
    const point_t before = shape.getFrameRect().pos;
    shape.move({0.0, 0.0});
    const point_t after = shape.getFrameRect().pos;
    shape.scale(k);
    const double dx = (before.x - after.x) * k + center.x * (1.0 - k);
    const double dy = (before.y - after.y) * k + center.y * (1.0 - k);
    shape.move(dx, dy);
  }

  void readScale(point_t& center, double& k)
  {
    std::cout << "Enter scale center and factor (cx cy k): ";
    if (!(std::cin >> center.x >> center.y >> k) || k <= 0.0 || !std::isfinite(k) || !std::isfinite(center.x)
        || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Incorrect scale parameters");
    }
    char c = 0;
    while (std::cin.get(c) && c != '\n')
    {
      if (c != ' ' && c != '\t' && c != '\r')
      {
        throw std::invalid_argument("Unexpected input");
      }
    }
  }

  void printFrame(const rectangle_t& frame)
  {
    if (!std::isfinite(frame.pos.x) || !std::isfinite(frame.pos.y) || !std::isfinite(frame.width)
        || !std::isfinite(frame.height))
    {
      throw std::overflow_error("Frame is out of range");
    }
    std::cout << "pos(" << frame.pos.x << ", " << frame.pos.y << "), w=" << frame.width << ", h=" << frame.height
              << "\n";
  }

  void printShapeInfo(const Shape& shape, const char* name)
  {
    const double area = shape.getArea();
    if (!std::isfinite(area) || area <= 0.0)
    {
      throw std::overflow_error("Area is out of range");
    }
    std::cout << name << ":\n  Area: " << area << "\n  FrameRect: ";
    printFrame(shape.getFrameRect());
  }

  void printSummary(double area, const rectangle_t& frame)
  {
    if (!std::isfinite(area))
    {
      throw std::overflow_error("Total area is out of range");
    }
    std::cout << "\n--- Summary ---\nTotal area: " << area << "\nOverall bounding box: ";
    printFrame(frame);
    std::cout << "\n";
  }
}
