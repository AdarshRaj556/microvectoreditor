#include <QPainter>
#include <memory>
#include <optional>
#include <utility>

#include "model/actions/move_action.h"
#include "model/actions/resize_action.h"
#include "model/bounding_box.h"
#include "model/diagram.h"
#include "model/objects/graphics_object.h"

// This file contains logic for live interaction (move/resize). Since the action
// is performed continuously, the user needs to commit the action (example, by
// lifting the mouse up) to push it on the undo/redo stack
namespace microvectoreditor {
namespace model {

void Diagram::BeginMove() {
  if (!selected_index_) return;  // should not happen

  ongoing_action_ = OngoingAction::kMove;

  // Reset state for move
  current_dx_ = 0.0;
  current_dy_ = 0.0;
  selected_modified_ = false;
}

void Diagram::MoveSelected(double dx, double dy) {
  if (!selected_index_ || ongoing_action_ != OngoingAction::kMove) return;

  if (dx == 0.0 && dy == 0.0) return;  // No point in moving
  selected_modified_ = true;

  GraphicsObject& selected_object{ObjectAt(selected_index_.value())};
  selected_object.Move(dx, dy);
  current_dx_ += dx;
  current_dy_ += dy;
}

void Diagram::BeginResize() {
  if (!selected_index_) return;  // should not happen

  GraphicsObject& selected_object{ObjectAt(selected_index_.value())};
  ongoing_action_ = OngoingAction::kResize;

  // Reset state for resize
  before_box_ = selected_object.GetBoundingBox();
  selected_modified_ = false;
}

void Diagram::ResizeSelected(const BoundingBox& box) {
  if (!selected_index_ || ongoing_action_ != OngoingAction::kResize) return;

  selected_modified_ = true;  // A small resize is still a resize

  GraphicsObject& selected_object{ObjectAt(selected_index_.value())};
  selected_object.Resize(box);
}

void Diagram::CommitAction() {
  // Complete the action. Reset state and move the action to undo/redo stack
  if (!selected_index_ || ongoing_action_ == OngoingAction::kNone) return;

  if (!selected_modified_) {
    // No point in commiting action if object is unmodified
    ongoing_action_ = OngoingAction::kNone;
    return;
  }

  if (ongoing_action_ == OngoingAction::kMove) {
    // Move action
    auto action = std::make_unique<MoveAction>(*this, selected_index_.value(),
                                               current_dx_, current_dy_);
    NewAction(std::move(action));

    current_dx_ = 0.0;
    current_dy_ = 0.0;

  } else if (ongoing_action_ == OngoingAction::kResize) {
    // Resize action
    GraphicsObject& selected_object = ObjectAt(selected_index_.value());

    auto action = std::make_unique<ResizeAction>(
        *this, selected_index_.value(), before_box_,
        selected_object.GetBoundingBox());

    NewAction(std::move(action));
  }

  // Reset state
  selected_modified_ = false;
  ongoing_action_ = OngoingAction::kNone;
}

}  // namespace model
}  // namespace microvectoreditor
