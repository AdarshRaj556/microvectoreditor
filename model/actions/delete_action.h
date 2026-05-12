#ifndef MICROVECTOREDITOR_MODEL_ACTIONS_DELETE_ACTION_H_
#define MICROVECTOREDITOR_MODEL_ACTIONS_DELETE_ACTION_H_

#include <cstddef>
#include <memory>

#include "model/actions/action.h"
#include "model/diagram.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

class DeleteAction : public Action {  // Used in cut/delete
 public:
  // Object to delete is represented as the diagram + index
  DeleteAction(Diagram& diagram, size_t object_index);

  // From Action
  void Execute() override;
  void Unexecute() override;

 private:
  Diagram& diagram_;
  size_t object_index_;
  // Takes ownership of the object when it is deleted
  std::unique_ptr<GraphicsObject> object_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_ACTIONS_DELETE_ACTION_H_
