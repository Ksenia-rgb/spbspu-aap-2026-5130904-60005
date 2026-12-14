#include "./shapes/shape.hpp"

#include <stdexcept>

void tsulyauf::Shape::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Wrong scale!");
  }
  doScale(k);
}
