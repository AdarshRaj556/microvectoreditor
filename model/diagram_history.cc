#include <QPainter>
#include <memory>
#include <utility>

#include "model/diagram.h"

// This file provides an implementation of undo/redo stack
namespace microvectoreditor {
namespace model {

void Diagram::NewAction(std::unique_ptr<Action> action) {
  // User does a new action. Clear the undo stack
  undo_stack_.push(std::move(action));
  redo_stack_ = {};
}

void Diagram::Undo() {
  if (undo_stack_.empty()) return;  // No undo possible

  std::unique_ptr<Action> action = std::move(undo_stack_.top());
  undo_stack_.pop();

  action->Unexecute();
  redo_stack_.push(std::move(action));
}

void Diagram::Redo() {
  if (redo_stack_.empty()) return;  // No redo possible

  std::unique_ptr<Action> action = std::move(redo_stack_.top());
  redo_stack_.pop();

  action->Execute();
  undo_stack_.push(std::move(action));
}

// Statuses
bool Diagram::UndoEnabled() { return !undo_stack_.empty(); }
bool Diagram::RedoEnabled() { return !redo_stack_.empty(); }

}  // namespace model
}  // namespace microvectoreditor
