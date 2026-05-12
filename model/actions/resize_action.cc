#include "model/actions/resize_action.h"

#include "model/bounding_box.h"
#include "model/diagram.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

ResizeAction::ResizeAction(Diagram& diagram, size_t object_index,
                           const BoundingBox& before, const BoundingBox& after)
    : diagram_(diagram),
      object_index_(object_index),
      before_(before),
      after_(after) {}

void ResizeAction::Execute() {
  // Use after box
  diagram_.ObjectAt(object_index_).Resize(after_);
}

void ResizeAction::Unexecute() {
  // Use before box
  diagram_.ObjectAt(object_index_).Resize(before_);
}

}  // namespace model
}  // namespace microvectoreditor
