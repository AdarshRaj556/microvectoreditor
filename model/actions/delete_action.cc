#include "model/actions/delete_action.h"

#include <memory>
#include <utility>

#include "model/diagram.h"

namespace microvectoreditor {
namespace model {

DeleteAction::DeleteAction(Diagram& diagram, size_t object_index)
    : diagram_(diagram), object_index_(object_index) {}

void DeleteAction::Execute() {
  // Delete and store it for inserting it again
  object_ = diagram_.RemoveObjectAt(object_index_);
}

void DeleteAction::Unexecute() {
  // Add the object back
  diagram_.InsertObjectAt(object_index_, std::move(object_));
}

}  // namespace model
}  // namespace microvectoreditor
