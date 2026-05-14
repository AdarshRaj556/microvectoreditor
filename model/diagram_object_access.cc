#include <QPainter>
#include <cstddef>
#include <memory>
#include <optional>
#include <utility>

#include "model/diagram.h"
#include "model/objects/graphics_object.h"

// This file provides functions that allow low-level access to the object_
// container. This is required for Actions.
namespace microvectoreditor {
namespace model {

size_t Diagram::GetNumberOfObjects() const { return objects_.size(); }

// const and non-const overload of ObjectAt
const GraphicsObject& Diagram::ObjectAt(size_t object_index) const {
  return *objects_[object_index];
}
GraphicsObject& Diagram::ObjectAt(size_t object_index) {
  return *objects_[object_index];
}

void Diagram::InsertObjectAt(size_t index,
                             std::unique_ptr<GraphicsObject> object) {
  objects_.insert(objects_.begin() + index, std::move(object));
}

std::unique_ptr<GraphicsObject> Diagram::RemoveObjectAt(size_t index) {
  std::optional<size_t> selected = GetSelectedIndex();

  // The selected index needs to be shifted to ensure same object remains
  // selected
  if (selected) {
    if (selected.value() == index) {
      ClearSelection();
    } else if (selected.value() > index) {
      SelectObject(selected.value() - 1);
    }
  }

  std::unique_ptr<GraphicsObject> object = std::move(objects_[index]);

  objects_.erase(objects_.begin() + index);
  return object;
}

}  // namespace model
}  // namespace microvectoreditor
