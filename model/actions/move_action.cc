#include "model/actions/move_action.h"

#include <cstddef>

namespace microvectoreditor {
namespace model {

MoveAction::MoveAction(Diagram& diagram, size_t object_index, double dx,
                       double dy)
    : diagram_(diagram), object_index_(object_index), dx_(dx), dy_(dy) {}

void MoveAction::Execute() { diagram_.ObjectAt(object_index_).Move(dx_, dy_); }

void MoveAction::Unexecute() {
  // Inverse move (-dx, -dy)
  diagram_.ObjectAt(object_index_).Move(-dx_, -dy_);
}

}  // namespace model
}  // namespace microvectoreditor
