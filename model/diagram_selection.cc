#include <QPainter>
#include <cstddef>
#include <memory>
#include <optional>

#include "model/diagram.h"
#include "model/objects/graphics_object.h"

// This file provides utilities for selecting and deselecting an object
namespace microvectoreditor {
namespace model {

std::optional<size_t> Diagram::ContainsPoint(double x, double y) {
  // Check in reverse order since the objects with higher index are on top
  // (z-index) and thus should be selected first
  for (size_t i{objects_.size()}; i > 0; --i) {
    size_t index = i - 1;
    if (objects_[index]->ContainsPoint(x, y)) return index;
  }

  return std::nullopt;
}

void Diagram::SelectObject(size_t object_index) {
  selected_index_ = object_index;
}

void Diagram::ClearSelection() { selected_index_ = std::nullopt; }

std::optional<size_t> Diagram::GetSelectedIndex() const {
  return selected_index_;
}

}  // namespace model
}  // namespace microvectoreditor
