#include "include/composite.hpp"
#include <stdexcept>

namespace evsyukov {
  namespace {
    constexpr double k_half = 0.5;
    constexpr double k_zero = 0.0;
    constexpr size_t k_first_index = 0;
    constexpr size_t k_one = 1;

    constexpr const char *k_err_add_index = "Error composite add: index must not exceed shapes size";
    constexpr const char *k_err_index = "Error composite: index must be less than shapes size";
    constexpr const char *k_err_empty = "Error composite: composite shape is empty";
    constexpr const char *k_err_scale = "Error composite scale: factor must be positive";

    double minOf(const double a, const double b) noexcept
    {
      return (a < b) ? a : b;
    }

    double maxOf(const double a, const double b) noexcept
    {
      return (a > b) ? a : b;
    }

    CompositeShape::CompositeShape() noexcept:
      shapes_(nullptr),
      size_(k_first_index)
    {}

    CompositeShape::CompositeShape(const CompositeShape &other):
      shapes_(other.size_ > k_first_index ? new Shape *[other.size_] : nullptr),
      size_(k_first_index)
    {
      try {
        for (size_t i = k_first_index; i < other.size_; ++i) {
          shapes_[i] = other.shapes_[i]->clone();
          ++size_;
        }
      } catch (...) {
        clear();
        throw;
      }
    }

    CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
      shapes_(other.shapes_),
      size_(other.size_)
    {
      other.shapes_ = nullptr;
      other.size_ = k_first_index;
    }

    CompositeShape &CompositeShape::operator=(const CompositeShape &other)
    {
      if (this != &other) {
        CompositeShape tmp(other);
        swap(tmp);
      }
      return *this;
    }

    CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
    {
      if (this != &other) {
        clear();
        shapes_ = other.shapes_;
        size_ = other.size_;
        other.shapes_ = nullptr;
        other.size_ = k_first_index;
      }
      return *this;
    }

    CompositeShape::~CompositeShape()
    {
      clear();
    }

    void CompositeShape::swap(CompositeShape &other) noexcept
    {
      Shape **const tmp_shapes = shapes_;
      shapes_ = other.shapes_;
      other.shapes_ = tmp_shapes;

      const size_t tmp_size = size_;
      size_ = other.size_;
      other.size_ = tmp_size;
    }

    void CompositeShape::clear() noexcept
    {
      for (size_t i = k_first_index; i < size_; ++i) {
        delete shapes_[i];
      }
      delete[] shapes_;
      shapes_ = nullptr;
      size_ = k_first_index;
    }

    size_t CompositeShape::size() const noexcept
    {
      return size_;
    }

    bool CompositeShape::empty() const noexcept
    {
      return size_ == k_first_index;
    }

    void CompositeShape::add(const size_t index, const Shape &shape)
    {
      if (index > size_) {
        throw std::out_of_range(k_err_add_index);
      }
      Shape *const cloned = shape.clone();
      Shape **new_shapes = nullptr;
      try {
        new_shapes = new Shape *[size_ + k_one];
      } catch (...) {
        delete cloned;
        throw;
      }
      for (size_t i = k_first_index; i < index; ++i) {
        new_shapes[i] = shapes_[i];
      }
      new_shapes[index] = cloned;
      for (size_t i = index; i < size_; ++i) {
        new_shapes[i + k_one] = shapes_[i];
      }
      delete[] shapes_;
      shapes_ = new_shapes;
      ++size_;
    }

    void CompositeShape::append(const Shape &shape)
    {
      add(size_, shape);
    }

    void CompositeShape::preappend(const Shape &shape)
    {
      add(k_first_index, shape);
    }

    Shape &CompositeShape::at(const size_t index)
    {
      if (index >= size_) {
        throw std::out_of_range(k_err_index);
      }
      return *shapes_[index];
    }

    const Shape &CompositeShape::at(const size_t index) const
    {
      if (index >= size_) {
        throw std::out_of_range(k_err_index);
      }
      return *shapes_[index];
    }

    Shape &CompositeShape::get(const size_t index) noexcept
    {
      return *shapes_[index];
    }

    const Shape &CompositeShape::get(const size_t index) const noexcept
    {
      return *shapes_[index];
    }

    Shape &CompositeShape::first()
    {
      return at(k_first_index);
    }

    const Shape &CompositeShape::first() const
    {
      return at(k_first_index);
    }

    Shape &CompositeShape::last()
    {
      if (size_ == k_first_index) {
        throw std::out_of_range(k_err_empty);
      }
      return at(size_ - k_one);
    }

    const Shape &CompositeShape::last() const
    {
      if (size_ == k_first_index) {
        throw std::out_of_range(k_err_empty);
      }
      return at(size_ - k_one);
    }

    void CompositeShape::remove(const size_t index)
    {
      if (index >= size_) {
        throw std::out_of_range(k_err_index);
      }
      delete shapes_[index];
      for (size_t i = index + k_one; i < size_; ++i) {
        shapes_[i - k_one] = shapes_[i];
      }
      --size_;
      if (size_ == k_first_index) {
        delete[] shapes_;
        shapes_ = nullptr;
      }
    }

    void CompositeShape::dropFirst()
    {
      if (size_ == k_first_index) {
        throw std::out_of_range(k_err_empty);
      }
      remove(k_first_index);
    }

    void CompositeShape::dropLast()
    {
      if (size_ == k_first_index) {
        throw std::out_of_range(k_err_empty);
      }
      remove(size_ - k_one);
    }

    double CompositeShape::getArea() const noexcept
    {
      double sum = k_zero;
      for (size_t i = k_first_index; i < size_; ++i) {
        sum += shapes_[i]->getArea();
      }
      return sum;
    }

    rectangle_t CompositeShape::getFrameRect() const noexcept
    {
      if (size_ == k_first_index) {
        return {k_zero, k_zero, {k_zero, k_zero}};
      }
      const rectangle_t first_frame = shapes_[k_first_index]->getFrameRect();
      double min_x = first_frame.pos.x - first_frame.width * k_half;
      double max_x = first_frame.pos.x + first_frame.width * k_half;
      double min_y = first_frame.pos.y - first_frame.height * k_half;
      double max_y = first_frame.pos.y + first_frame.height * k_half;
      for (size_t i = k_one; i < size_; ++i) {
        const rectangle_t frame = shapes_[i]->getFrameRect();
        min_x = minOf(min_x, frame.pos.x - frame.width * k_half);
        max_x = maxOf(max_x, frame.pos.x + frame.width * k_half);
        min_y = minOf(min_y, frame.pos.y - frame.height * k_half);
        max_y = maxOf(max_y, frame.pos.y + frame.height * k_half);
      }
      return {max_x - min_x, max_y - min_y, {(min_x + max_x) * k_half, (min_y + max_y) * k_half}};
    }

    void CompositeShape::move(const double dx, const double dy) noexcept
    {
      for (size_t i = k_first_index; i < size_; ++i) {
        shapes_[i]->move(dx, dy);
      }
    }

    void CompositeShape::move(const point_t &target) noexcept
    {
      const point_t center = getFrameRect().pos;
      move(target.x - center.x, target.y - center.y);
    }

    void CompositeShape::scale(const double k)
    {
      if (k <= k_zero) {
        throw std::invalid_argument(k_err_scale);
      }
      const point_t center = getFrameRect().pos;
      for (size_t i = k_first_index; i < size_; ++i) {
        const point_t before = shapes_[i]->getFrameRect().pos;
        shapes_[i]->scale(k);
        const point_t after = shapes_[i]->getFrameRect().pos;
        const double target_x = center.x + k * (before.x - center.x);
        const double target_y = center.y + k * (before.y - center.y);
        shapes_[i]->move(target_x - after.x, target_y - after.y);
      }
    }

    Shape *CompositeShape::clone() const
    {
      return new CompositeShape(*this);
    }
