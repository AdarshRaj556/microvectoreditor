#ifndef MICROVECTOREDITOR_MODEL_ACTIONS_MOVE_ACTION_H_
#define MICROVECTOREDITOR_MODEL_ACTIONS_MOVE_ACTION_H_

#include <cstddef>

#include "model/actions/action.h"
#include "model/diagram.h"

namespace microvectoreditor {
namespace model {

class MoveAction : public Action {
 public:
  // Action is stored as the delta of position
  MoveAction(Diagram& diagram, size_t object_index, double dx, double dy);

  void Execute() override;
  void Unexecute() override;

 private:
  Diagram& diagram_;
  size_t object_index_;
  double dx_;
  double dy_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_ACTIONS_MOVE_ACTION_H_
