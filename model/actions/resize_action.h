#ifndef MICROVECTOREDITOR_MODEL_ACTIONS_RESIZE_ACTION_H_
#define MICROVECTOREDITOR_MODEL_ACTIONS_RESIZE_ACTION_H_

#include <cstddef>

#include "model/actions/action.h"
#include "model/bounding_box.h"
#include "model/diagram.h"

namespace microvectoreditor {
namespace model {

class ResizeAction : public Action {
 public:
  // Action is stored as before and after bounding boxes
  ResizeAction(Diagram& diagram, size_t object_index, const BoundingBox& before,
               const BoundingBox& after);

  // From Action
  void Execute() override;
  void Unexecute() override;

 private:
  Diagram& diagram_;
  size_t object_index_;
  BoundingBox before_;
  BoundingBox after_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_ACTIONS_RESIZE_ACTION_H_
