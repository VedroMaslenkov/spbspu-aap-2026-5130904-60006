#include "composite-shape.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <string>

namespace usanov {

  namespace {

    bool containsShape(const std::vector< std::shared_ptr< Shape > >& items, const std::shared_ptr< Shape >& shape)
    {
      return std::find(items.begin(), items.end(), shape) != items.end();
    }

    void checkNotNull(const std::shared_ptr< Shape >& shape)
    {
      if (!shape) {
        throw std::invalid_argument("CompositeShape: пустой указатель на фигуру");
      }
    }

    void checkIndex(std::size_t index, std::size_t size, const char* where)
    {
      if (index >= size) {
        throw std::out_of_range(std::string(where) + ": индекс вне диапазона");
      }
    }

    std::vector< std::shared_ptr< Shape > > uniqueItems(const std::vector< std::shared_ptr< Shape > >& items)
    {
      std::vector< std::shared_ptr< Shape > > unique;
      unique.reserve(items.size());
      for (const auto& item : items) {
        if (!containsShape(unique, item)) {
          unique.push_back(item);
        }
      }
      return unique;
    }

  }

  CompositeShape::CompositeShape(const CompositeShape& other)
  {
    items_.reserve(other.items_.size());
    for (const ShapePtr& item : other.items_) {
      items_.push_back(ShapePtr(item->clone()));
    }
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other) {
      CompositeShape copy(other);
      items_.swap(copy.items_);
    }
    return *this;
  }

  CompositeShape CompositeShape::sharedCopy() const
  {
    CompositeShape result;
    result.items_ = items_;
    return result;
  }

  void CompositeShape::insertItems(std::size_t pos, std::vector< ShapePtr > items)
  {
    if (pos > items_.size()) {
      throw std::out_of_range("CompositeShape: недопустимая позиция вставки");
    }
    items_.insert(std::next(items_.begin(), static_cast< std::ptrdiff_t >(pos)), std::make_move_iterator(items.begin()),
        std::make_move_iterator(items.end()));
  }

  std::size_t CompositeShape::mergeItems(std::size_t pos, const std::vector< ShapePtr >& items)
  {
    if (pos > items_.size()) {
      throw std::out_of_range("CompositeShape: недопустимая позиция слияния");
    }
    std::vector< ShapePtr > fresh;
    std::size_t skipped = 0;
    for (const ShapePtr& item : items) {
      checkNotNull(item);
      if (containsShape(items_, item) || containsShape(fresh, item)) {
        ++skipped;
      } else {
        fresh.push_back(item);
      }
    }
    insertItems(pos, std::move(fresh));
    return skipped;
  }

  void CompositeShape::preappend(ShapePtr shape)
  {
    checkNotNull(shape);
    insertItems(0, std::vector< ShapePtr >{std::move(shape)});
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    insertItems(0, other.items_);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    insertItems(0, std::move(other.items_));
    other.items_.clear();
  }

  CompositeShape CompositeShape::preappend(ShapePtr shape) const
  {
    CompositeShape result = sharedCopy();
    result.preappend(std::move(shape));
    return result;
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    CompositeShape result = sharedCopy();
    result.preappend(other);
    return result;
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    CompositeShape result = sharedCopy();
    result.preappend(std::move(other));
    return result;
  }

  void CompositeShape::append(ShapePtr shape)
  {
    checkNotNull(shape);
    insertItems(items_.size(), std::vector< ShapePtr >{std::move(shape)});
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    insertItems(items_.size(), other.items_);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    insertItems(items_.size(), std::move(other.items_));
    other.items_.clear();
  }

  CompositeShape CompositeShape::append(ShapePtr shape) const
  {
    CompositeShape result = sharedCopy();
    result.append(std::move(shape));
    return result;
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    CompositeShape result = sharedCopy();
    result.append(other);
    return result;
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    CompositeShape result = sharedCopy();
    result.append(std::move(other));
    return result;
  }

  void CompositeShape::add(std::size_t pos, ShapePtr shape)
  {
    checkNotNull(shape);
    insertItems(pos, std::vector< ShapePtr >{std::move(shape)});
  }

  void CompositeShape::add(std::size_t pos, const CompositeShape& other)
  {
    insertItems(pos, other.items_);
  }

  void CompositeShape::add(std::size_t pos, CompositeShape&& other)
  {
    insertItems(pos, std::move(other.items_));
    other.items_.clear();
  }

  CompositeShape CompositeShape::add(std::size_t pos, ShapePtr shape) const
  {
    CompositeShape result = sharedCopy();
    result.add(pos, std::move(shape));
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t pos, const CompositeShape& other) const
  {
    CompositeShape result = sharedCopy();
    result.add(pos, other);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t pos, CompositeShape&& other) const
  {
    CompositeShape result = sharedCopy();
    result.add(pos, std::move(other));
    return result;
  }

  std::size_t CompositeShape::premerge(ShapePtr shape)
  {
    checkNotNull(shape);
    return mergeItems(0, std::vector< ShapePtr >{std::move(shape)});
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeItems(0, other.items_);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    const std::size_t skipped = mergeItems(0, other.items_);
    other.items_.clear();
    return skipped;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(ShapePtr shape) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.premerge(std::move(shape));
    return {std::move(result), skipped};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(const CompositeShape& other) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.premerge(other);
    return {std::move(result), skipped};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(CompositeShape&& other) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.premerge(std::move(other));
    return {std::move(result), skipped};
  }

  std::size_t CompositeShape::merge(ShapePtr shape)
  {
    checkNotNull(shape);
    return mergeItems(items_.size(), std::vector< ShapePtr >{std::move(shape)});
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeItems(items_.size(), other.items_);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    const std::size_t skipped = mergeItems(items_.size(), other.items_);
    other.items_.clear();
    return skipped;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(ShapePtr shape) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.merge(std::move(shape));
    return {std::move(result), skipped};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(const CompositeShape& other) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.merge(other);
    return {std::move(result), skipped};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(CompositeShape&& other) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.merge(std::move(other));
    return {std::move(result), skipped};
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, ShapePtr shape)
  {
    checkNotNull(shape);
    return mergeItems(pos, std::vector< ShapePtr >{std::move(shape)});
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, const CompositeShape& other)
  {
    return mergeItems(pos, other.items_);
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, CompositeShape&& other)
  {
    const std::size_t skipped = mergeItems(pos, other.items_);
    other.items_.clear();
    return skipped;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t pos, ShapePtr shape) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.mergeAt(pos, std::move(shape));
    return {std::move(result), skipped};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t pos, const CompositeShape& other) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.mergeAt(pos, other);
    return {std::move(result), skipped};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t pos, CompositeShape&& other) const
  {
    CompositeShape result = sharedCopy();
    const std::size_t skipped = result.mergeAt(pos, std::move(other));
    return {std::move(result), skipped};
  }

  std::size_t CompositeShape::merge()
  {
    std::vector< ShapePtr > unique = uniqueItems(items_);
    const std::size_t removed = items_.size() - unique.size();
    items_.swap(unique);
    return removed;
  }

  std::size_t CompositeShape::merge() const
  {
    return items_.size() - uniqueItems(items_).size();
  }

  Shape& CompositeShape::first()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::first: фигура пуста");
    }
    return *items_.front();
  }

  const Shape& CompositeShape::first() const
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::first: фигура пуста");
    }
    return *items_.front();
  }

  Shape& CompositeShape::last()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::last: фигура пуста");
    }
    return *items_.back();
  }

  const Shape& CompositeShape::last() const
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::last: фигура пуста");
    }
    return *items_.back();
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    checkIndex(index, items_.size(), "CompositeShape::at");
    return *items_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    checkIndex(index, items_.size(), "CompositeShape::at");
    return *items_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *items_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *items_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    checkIndex(index, items_.size(), "CompositeShape::remove");
    items_.erase(std::next(items_.begin(), static_cast< std::ptrdiff_t >(index)));
  }

  void CompositeShape::dropFirst()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::dropFirst: фигура пуста");
    }
    items_.erase(items_.begin());
  }

  void CompositeShape::dropLast()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::dropLast: фигура пуста");
    }
    items_.pop_back();
  }

  void CompositeShape::clear()
  {
    items_.clear();
  }

  std::size_t CompositeShape::size() const
  {
    return items_.size();
  }

  bool CompositeShape::empty() const
  {
    return items_.empty();
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    items_.reserve(new_capacity);
  }

  void CompositeShape::shrink()
  {
    items_.shrink_to_fit();
  }

  std::size_t CompositeShape::capacity() const
  {
    return items_.capacity();
  }

}
