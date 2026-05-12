#ifndef MICROVECTOREDITOR_MODEL_ACTIONS_CREATE_ACTION_H_
#define MICROVECTOREDITOR_MODEL_ACTIONS_CREATE_ACTION_H_

#include <cstddef>
#include <memory>

#include "model/actions/action.h"
#include "model/diagram.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

class CreateAction : public Action {  // Used in create/paste
 public:
  // Create needs to take ownership of the object to store it when the action is
  // undoed
  CreateAction(std::unique_ptr<GraphicsObject> object, Diagram& diagram,
               size_t object_index);

  // From Action
  void Execute() override;
  void Unexecute() override;

 private:
  Diagram& diagram_;
  size_t object_index_;
  std::unique_ptr<GraphicsObject> object_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_ACTIONS_CREATE_ACTION_H_
