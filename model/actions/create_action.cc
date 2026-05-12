#include "model/actions/create_action.h"

#include <memory>
#include <utility>

#include "model/diagram.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

CreateAction::CreateAction(std::unique_ptr<GraphicsObject> object,
                           Diagram& diagram, size_t object_index)
    : diagram_(diagram),
      object_index_(object_index),
      object_(std::move(object)) {}

void CreateAction::Execute() {
  // Insert object at the required index. Can be objects.size() if it is a new
  // object
  diagram_.InsertObjectAt(object_index_, std::move(object_));
}

void CreateAction::Unexecute() {
  // Delete object
  object_ = diagram_.RemoveObjectAt(object_index_);
}

}  // namespace model
}  // namespace microvectoreditor
