#include "./shapes/composite-shape.hpp"
#include <stdexcept>

namespace kirillin {

namespace {
void swapMembers(Shape **&ad, std::size_t &as, std::size_t &ac, Shape **&bd,
                 std::size_t &bs, std::size_t &bc) {
  Shape **td = ad;
  ad = bd;
  bd = td;
  std::size_t ts = as;
  as = bs;
  bs = ts;
  std::size_t tc = ac;
  ac = bc;
  bc = tc;
}
} // namespace

CompositeShape::CompositeShape() : data_(nullptr), size_(0), capacity_(0) {}

CompositeShape::CompositeShape(Shape *shape) : CompositeShape() {
  if (shape)
    append(shape);
}

CompositeShape::CompositeShape(const CompositeShape &o) : CompositeShape() {
  reserve(o.size_);
  for (std::size_t i = 0; i < o.size_; ++i)
    if (o.data_[i])
      data_[size_++] = o.data_[i]->clone();
}

CompositeShape::CompositeShape(CompositeShape &&o) noexcept
    : data_(o.data_), size_(o.size_), capacity_(o.capacity_) {
  o.data_ = nullptr;
  o.size_ = 0;
  o.capacity_ = 0;
}

CompositeShape::~CompositeShape() {
  clear();
  delete[] data_;
}

CompositeShape &CompositeShape::operator=(const CompositeShape &o) {
  if (this != &o) {
    CompositeShape tmp(o);
    swapMembers(data_, size_, capacity_, tmp.data_, tmp.size_, tmp.capacity_);
  }
  return *this;
}

CompositeShape &CompositeShape::operator=(CompositeShape &&o) noexcept {
  if (this != &o) {
    clear();
    delete[] data_;
    data_ = o.data_;
    size_ = o.size_;
    capacity_ = o.capacity_;
    o.data_ = nullptr;
    o.size_ = 0;
    o.capacity_ = 0;
  }
  return *this;
}

void CompositeShape::ensureCapacity(std::size_t n) {
  if (n <= capacity_)
    return;
  Shape **nd = new Shape *[n];
  for (std::size_t i = 0; i < size_; ++i)
    nd[i] = data_[i];
  delete[] data_;
  data_ = nd;
  capacity_ = n;
}

void CompositeShape::insertPointer(Shape *s, std::size_t idx) {
  if (!s)
    return;
  if (idx > size_)
    throw std::out_of_range("add index out of range");
  ensureCapacity(size_ + 1);
  for (std::size_t i = size_; i > idx; --i)
    data_[i] = data_[i - 1];
  data_[idx] = s;
  ++size_;
}

bool CompositeShape::containsPointer(const Shape *s) const {
  for (std::size_t i = 0; i < size_; ++i)
    if (data_[i] == s)
      return true;
  return false;
}

void CompositeShape::preappend(Shape *s) { insertPointer(s, 0); }
void CompositeShape::append(Shape *s) { insertPointer(s, size_); }
void CompositeShape::add(Shape *s, std::size_t i) { insertPointer(s, i); }

void CompositeShape::preappend(const Shape &s) { preappend(s.clone()); }
void CompositeShape::append(const Shape &s) { append(s.clone()); }
void CompositeShape::add(const Shape &s, std::size_t i) { add(s.clone(), i); }

void CompositeShape::preappend(const CompositeShape &o) {
  for (std::size_t i = o.size_; i > 0; --i)
    if (o.data_[i - 1])
      preappend(o.data_[i - 1]->clone());
}
void CompositeShape::append(const CompositeShape &o) {
  for (std::size_t i = 0; i < o.size_; ++i)
    if (o.data_[i])
      append(o.data_[i]->clone());
}
void CompositeShape::add(const CompositeShape &o, std::size_t idx) {
  if (idx > size_)
    throw std::out_of_range("add index out of range");
  std::size_t ins = 0;
  for (std::size_t i = 0; i < o.size_; ++i)
    if (o.data_[i]) {
      add(o.data_[i]->clone(), idx + ins);
      ++ins;
    }
}

void CompositeShape::preappend(CompositeShape &&o) {
  if (this == &o)
    return;
  for (std::size_t i = o.size_; i > 0; --i) {
    if (o.data_[i - 1]) {
      Shape *p = o.data_[i - 1];
      o.data_[i - 1] = nullptr;
      preappend(p);
    }
  }
  o.size_ = 0;
}
void CompositeShape::append(CompositeShape &&o) {
  if (this == &o)
    return;
  for (std::size_t i = 0; i < o.size_; ++i) {
    if (o.data_[i]) {
      Shape *p = o.data_[i];
      o.data_[i] = nullptr;
      append(p);
    }
  }
  o.size_ = 0;
}
void CompositeShape::add(CompositeShape &&o, std::size_t idx) {
  if (this == &o)
    return;
  if (idx > size_)
    throw std::out_of_range("add index out of range");
  std::size_t ins = 0;
  for (std::size_t i = 0; i < o.size_; ++i) {
    if (o.data_[i]) {
      Shape *p = o.data_[i];
      o.data_[i] = nullptr;
      add(p, idx + ins);
      ++ins;
    }
  }
  o.size_ = 0;
}

CompositeShape CompositeShape::preappend(const CompositeShape &o) const {
  CompositeShape r(*this);
  r.preappend(o);
  return r;
}
CompositeShape CompositeShape::append(const CompositeShape &o) const {
  CompositeShape r(*this);
  r.append(o);
  return r;
}
CompositeShape CompositeShape::add(const CompositeShape &o,
                                   std::size_t i) const {
  CompositeShape r(*this);
  r.add(o, i);
  return r;
}
CompositeShape CompositeShape::preappend(const Shape &s) const {
  CompositeShape r(*this);
  r.preappend(s);
  return r;
}
CompositeShape CompositeShape::append(const Shape &s) const {
  CompositeShape r(*this);
  r.append(s);
  return r;
}
CompositeShape CompositeShape::add(const Shape &s, std::size_t i) const {
  CompositeShape r(*this);
  r.add(s, i);
  return r;
}

Shape *&CompositeShape::first() {
  if (empty())
    throw std::out_of_range("first on empty");
  return data_[0];
}
const Shape *const &CompositeShape::first() const {
  if (empty())
    throw std::out_of_range("first on empty");
  return data_[0];
}
Shape *&CompositeShape::last() {
  if (empty())
    throw std::out_of_range("last on empty");
  return data_[size_ - 1];
}
const Shape *const &CompositeShape::last() const {
  if (empty())
    throw std::out_of_range("last on empty");
  return data_[size_ - 1];
}
Shape *&CompositeShape::at(std::size_t i) {
  if (i >= size_)
    throw std::out_of_range("at out of range");
  return data_[i];
}
const Shape *const &CompositeShape::at(std::size_t i) const {
  if (i >= size_)
    throw std::out_of_range("at out of range");
  return data_[i];
}
Shape *&CompositeShape::get(std::size_t i) { return data_[i]; }
const Shape *const &CompositeShape::get(std::size_t i) const {
  return data_[i];
}

void CompositeShape::remove(std::size_t i) {
  if (i >= size_)
    throw std::out_of_range("remove out of range");
  delete data_[i];
  for (std::size_t j = i; j + 1 < size_; ++j)
    data_[j] = data_[j + 1];
  --size_;
}
void CompositeShape::dropFirst() {
  if (empty())
    throw std::out_of_range("dropFirst");
  remove(0);
}
void CompositeShape::dropLast() {
  if (empty())
    throw std::out_of_range("dropLast");
  remove(size_ - 1);
}
void CompositeShape::clear() {
  for (std::size_t i = 0; i < size_; ++i)
    delete data_[i];
  size_ = 0;
}
std::size_t CompositeShape::size() const { return size_; }
bool CompositeShape::empty() const { return size_ == 0; }
void CompositeShape::reserve(std::size_t n) {
  if (n > capacity_)
    ensureCapacity(n);
}
void CompositeShape::shrink() {
  if (size_ == capacity_)
    return;
  if (size_ == 0) {
    delete[] data_;
    data_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape **nd = new Shape *[size_];
  for (std::size_t i = 0; i < size_; ++i)
    nd[i] = data_[i];
  delete[] data_;
  data_ = nd;
  capacity_ = size_;
}
std::size_t CompositeShape::capacity() const { return capacity_; }

std::size_t CompositeShape::merge() {
  std::size_t dup = 0, w = 0;
  for (std::size_t i = 0; i < size_; ++i) {
    Shape *p = data_[i];
    if (!p)
      continue;
    bool seen = false;
    for (std::size_t j = 0; j < w; ++j)
      if (data_[j] == p) {
        seen = true;
        break;
      }
    if (seen)
      ++dup;
    else
      data_[w++] = p;
  }
  size_ = w;
  return dup;
}

std::size_t CompositeShape::merge(Shape *s) {
  if (!s)
    return 0;
  if (containsPointer(s))
    return 1;
  append(s);
  return 0;
}
std::size_t CompositeShape::merge(const Shape &s) {
  if (containsPointer(&s))
    return 1;
  append(s.clone());
  return 0;
}
std::size_t CompositeShape::merge(const CompositeShape &o) {
  if (this == &o)
    return merge();
  std::size_t dup = 0;
  const Shape **seen = new const Shape *[o.size_ ? o.size_ : 1];
  std::size_t sc = 0;
  for (std::size_t i = 0; i < o.size_; ++i) {
    Shape *p = o.data_[i];
    if (!p)
      continue;
    bool was = containsPointer(p);
    if (!was)
      for (std::size_t j = 0; j < sc; ++j)
        if (seen[j] == p) {
          was = true;
          break;
        }
    if (was)
      ++dup;
    else {
      seen[sc++] = p;
      append(p->clone());
    }
  }
  delete[] seen;
  return dup;
}
std::size_t CompositeShape::merge(CompositeShape &&o) {
  if (this == &o)
    return merge();
  std::size_t dup = 0;
  for (std::size_t i = 0; i < o.size_; ++i) {
    Shape *p = o.data_[i];
    if (!p)
      continue;
    if (containsPointer(p)) {
      ++dup;
      o.data_[i] = nullptr;
    } else {
      o.data_[i] = nullptr;
      append(p);
    }
  }
  o.size_ = 0;
  return dup;
}

CompositeShape CompositeShape::merge(std::size_t &dupCount) const {
  CompositeShape r;
  dupCount = 0;
  const Shape **seen = new const Shape *[size_ ? size_ : 1];
  std::size_t sc = 0;
  for (std::size_t i = 0; i < size_; ++i) {
    Shape *p = data_[i];
    if (!p)
      continue;
    bool was = false;
    for (std::size_t j = 0; j < sc; ++j)
      if (seen[j] == p) {
        was = true;
        break;
      }
    if (was)
      ++dupCount;
    else {
      seen[sc++] = p;
      r.append(p->clone());
    }
  }
  delete[] seen;
  return r;
}

CompositeShape CompositeShape::merge(const CompositeShape &o,
                                     std::size_t &dupCount) const {
  CompositeShape r;
  dupCount = 0;
  const Shape **seen =
      new const Shape *[(size_ + o.size_) ? (size_ + o.size_) : 1];
  std::size_t sc = 0;
  for (std::size_t k = 0; k < 2; ++k) {
    const CompositeShape &src = (k == 0) ? *this : o;
    for (std::size_t i = 0; i < src.size_; ++i) {
      Shape *p = src.data_[i];
      if (!p)
        continue;
      bool was = false;
      for (std::size_t j = 0; j < sc; ++j)
        if (seen[j] == p) {
          was = true;
          break;
        }
      if (was)
        ++dupCount;
      else {
        seen[sc++] = p;
        r.append(p->clone());
      }
    }
  }
  delete[] seen;
  return r;
}

CompositeShape CompositeShape::merge(const Shape &s,
                                     std::size_t &dupCount) const {
  CompositeShape r(*this);
  if (containsPointer(&s)) {
    dupCount = 1;
    return r;
  }
  r.append(s.clone());
  dupCount = 0;
  return r;
}
std::size_t CompositeShape::premerge() { return merge(); }
std::size_t CompositeShape::premerge(Shape *s) {
  if (!s)
    return 0;
  if (containsPointer(s))
    return 1;
  preappend(s);
  return 0;
}
std::size_t CompositeShape::premerge(const Shape &s) {
  if (containsPointer(&s))
    return 1;
  preappend(s.clone());
  return 0;
}
std::size_t CompositeShape::premerge(const CompositeShape &o) {
  if (this == &o)
    return premerge();
  std::size_t dup = 0, cnt = 0;
  Shape **buf = new Shape *[o.size_ ? o.size_ : 1];
  const Shape **seen = new const Shape *[o.size_ ? o.size_ : 1];
  std::size_t sc = 0;
  for (std::size_t i = 0; i < o.size_; ++i) {
    Shape *p = o.data_[i];
    if (!p)
      continue;
    bool was = containsPointer(p);
    if (!was)
      for (std::size_t j = 0; j < sc; ++j)
        if (seen[j] == p) {
          was = true;
          break;
        }
    if (was)
      ++dup;
    else {
      seen[sc++] = p;
      buf[cnt++] = p->clone();
    }
  }
  for (std::size_t i = cnt; i > 0; --i)
    preappend(buf[i - 1]);
  delete[] buf;
  delete[] seen;
  return dup;
}
std::size_t CompositeShape::premerge(CompositeShape &&o) {
  if (this == &o)
    return premerge();
  std::size_t dup = 0, cnt = 0;
  Shape **buf = new Shape *[o.size_ ? o.size_ : 1];
  for (std::size_t i = 0; i < o.size_; ++i) {
    Shape *p = o.data_[i];
    if (!p)
      continue;
    bool was = containsPointer(p);
    if (!was)
      for (std::size_t j = 0; j < cnt; ++j)
        if (buf[j] == p) {
          was = true;
          break;
        }
    o.data_[i] = nullptr;
    if (was)
      ++dup;
    else
      buf[cnt++] = p;
  }
  o.size_ = 0;
  for (std::size_t i = cnt; i > 0; --i)
    preappend(buf[i - 1]);
  delete[] buf;
  return dup;
}

CompositeShape CompositeShape::premerge(std::size_t &dupCount) const {
  CompositeShape r(*this);
  dupCount = r.merge();
  return r;
}

CompositeShape CompositeShape::premerge(const CompositeShape &o,
                                        std::size_t &dupCount) const {
  CompositeShape r;
  dupCount = 0;
  const Shape **seen =
      new const Shape *[(size_ + o.size_) ? (size_ + o.size_) : 1];
  std::size_t sc = 0;
  Shape **buf = new Shape *[o.size_ ? o.size_ : 1];
  std::size_t cnt = 0;
  for (std::size_t i = 0; i < o.size_; ++i) {
    Shape *p = o.data_[i];
    if (!p)
      continue;
    bool was = false;
    for (std::size_t j = 0; j < sc; ++j)
      if (seen[j] == p) {
        was = true;
        break;
      }
    if (was)
      ++dupCount;
    else {
      seen[sc++] = p;
      buf[cnt++] = p->clone();
    }
  }
  for (std::size_t i = cnt; i > 0; --i)
    r.append(buf[i - 1]);
  for (std::size_t i = 0; i < size_; ++i) {
    Shape *p = data_[i];
    if (!p)
      continue;
    bool was = false;
    for (std::size_t j = 0; j < sc; ++j)
      if (seen[j] == p) {
        was = true;
        break;
      }
    if (was)
      ++dupCount;
    else {
      seen[sc++] = p;
      r.append(p->clone());
    }
  }
  delete[] buf;
  delete[] seen;
  return r;
}

CompositeShape CompositeShape::premerge(const Shape &s,
                                        std::size_t &dupCount) const {
  CompositeShape r(*this);
  if (containsPointer(&s)) {
    dupCount = 1;
    return r;
  }
  r.preappend(s.clone());
  dupCount = 0;
  return r;
}

std::size_t CompositeShape::mergeAt() { return merge(); }

CompositeShape CompositeShape::mergeAt(std::size_t &dupCount) const {
  CompositeShape r(*this);
  dupCount = r.merge();
  return r;
}

std::size_t CompositeShape::mergeAt(Shape *s, std::size_t idx) {
  if (!s)
    return 0;
  if (idx > size_)
    throw std::out_of_range("mergeAt index out of range");
  if (containsPointer(s))
    return 1;
  add(s, idx);
  return 0;
}
std::size_t CompositeShape::mergeAt(const Shape &s, std::size_t idx) {
  if (idx > size_)
    throw std::out_of_range("mergeAt index out of range");
  if (containsPointer(&s))
    return 1;
  add(s.clone(), idx);
  return 0;
}
std::size_t CompositeShape::mergeAt(const CompositeShape &o, std::size_t idx) {
  if (idx > size_)
    throw std::out_of_range("mergeAt index out of range");
  if (this == &o)
    return merge();
  std::size_t dup = 0, ins = 0;
  const Shape **seen = new const Shape *[o.size_ ? o.size_ : 1];
  std::size_t sc = 0;
  for (std::size_t i = 0; i < o.size_; ++i) {
    Shape *p = o.data_[i];
    if (!p)
      continue;
    bool was = containsPointer(p);
    if (!was)
      for (std::size_t j = 0; j < sc; ++j)
        if (seen[j] == p) {
          was = true;
          break;
        }
    if (was)
      ++dup;
    else {
      seen[sc++] = p;
      add(p->clone(), idx + ins);
      ++ins;
    }
  }
  delete[] seen;
  return dup;
}
std::size_t CompositeShape::mergeAt(CompositeShape &&o, std::size_t idx) {
  if (idx > size_)
    throw std::out_of_range("mergeAt index out of range");
  if (this == &o)
    return merge();
  std::size_t dup = 0, ins = 0;
  for (std::size_t i = 0; i < o.size_; ++i) {
    Shape *p = o.data_[i];
    if (!p)
      continue;
    if (containsPointer(p)) {
      ++dup;
      o.data_[i] = nullptr;
    } else {
      o.data_[i] = nullptr;
      add(p, idx + ins);
      ++ins;
    }
  }
  o.size_ = 0;
  return dup;
}

CompositeShape CompositeShape::mergeAt(const CompositeShape &o, std::size_t idx,
                                       std::size_t &dupCount) const {
  CompositeShape r(*this);
  dupCount = r.mergeAt(o, idx);
  return r;
}
CompositeShape CompositeShape::mergeAt(const Shape &s, std::size_t idx,
                                       std::size_t &dupCount) const {
  CompositeShape r(*this);
  if (idx > r.size_)
    throw std::out_of_range("mergeAt index out of range");
  if (r.containsPointer(&s)) {
    dupCount = 1;
    return r;
  }
  r.add(s.clone(), idx);
  dupCount = 0;
  return r;
}

} // namespace kirillin
