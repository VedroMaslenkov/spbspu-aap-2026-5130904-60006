#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include "shape.hpp"

namespace usanov {

  class CompositeShape {
  public:
    using ShapePtr = std::shared_ptr< Shape >;

    CompositeShape() = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept = default;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept = default;
    ~CompositeShape() = default;

    void preappend(ShapePtr shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(ShapePtr shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void append(ShapePtr shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(ShapePtr shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void add(std::size_t pos, ShapePtr shape);
    void add(std::size_t pos, const CompositeShape& other);
    void add(std::size_t pos, CompositeShape&& other);
    CompositeShape add(std::size_t pos, ShapePtr shape) const;
    CompositeShape add(std::size_t pos, const CompositeShape& other) const;
    CompositeShape add(std::size_t pos, CompositeShape&& other) const;

    std::size_t premerge(ShapePtr shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > premerge(ShapePtr shape) const;
    std::pair< CompositeShape, std::size_t > premerge(const CompositeShape& other) const;
    std::pair< CompositeShape, std::size_t > premerge(CompositeShape&& other) const;

    std::size_t merge(ShapePtr shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > merge(ShapePtr shape) const;
    std::pair< CompositeShape, std::size_t > merge(const CompositeShape& other) const;
    std::pair< CompositeShape, std::size_t > merge(CompositeShape&& other) const;

    std::size_t mergeAt(std::size_t pos, ShapePtr shape);
    std::size_t mergeAt(std::size_t pos, const CompositeShape& other);
    std::size_t mergeAt(std::size_t pos, CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t pos, ShapePtr shape) const;
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t pos, const CompositeShape& other) const;
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t pos, CompositeShape&& other) const;

    std::size_t merge();
    std::size_t merge() const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const;
    bool empty() const;
    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const;

  private:
    CompositeShape sharedCopy() const;

    void insertItems(std::size_t pos, std::vector< ShapePtr > items);
    std::size_t mergeItems(std::size_t pos, const std::vector< ShapePtr >& items);

    std::vector< ShapePtr > items_;
  };

}

#endif
