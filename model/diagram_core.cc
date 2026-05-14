#include "model/diagram.h"

#include <QPainter>
#include <cstddef>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <utility>

#include "model/actions/create_action.h"
#include "model/actions/delete_action.h"
#include "model/bounding_box.h"
#include "model/objects/graphics_object.h"

// This file provides core functions of an object (intended to be used by the
// GUI) The following actions are provided: Add, Delete, Render, Clear,
// Convert to SVG
namespace microvectoreditor {
namespace model {

void Diagram::AddObject(std::unique_ptr<GraphicsObject> object) {
  // execute using CreateAction
  size_t new_object_index = GetNumberOfObjects();

  auto action{std::make_unique<CreateAction>(std::move(object), *this,
                                             new_object_index)};
  action->Execute();
  NewAction(std::move(action));
}

void Diagram::DeleteSelected() {
  // execute using DeleteAction
  if (!selected_index_) return;  // should not happen

  auto action{std::make_unique<DeleteAction>(*this, selected_index_.value())};
  action->Execute();
  NewAction(std::move(action));

  // Reset selected index on deletion
  selected_index_ = std::nullopt;
}

void Diagram::Clear() {
  // copied_element_.reset(); Does not reset the clipboard.
  // Reset the state
  objects_.clear();
  undo_stack_ = {};
  redo_stack_ = {};
  selected_index_ = std::nullopt;
  before_box_ = {};
  current_dx_ = 0.0;
  current_dy_ = 0.0;
  selected_modified_ = false;
  ongoing_action_ = OngoingAction::kNone;
}

void Diagram::Render(QPainter& painter) const {
  // Render in forward order
  for (size_t i{0}; i < objects_.size(); ++i) {
    objects_[i]->Render(painter);
  }
}

std::string Diagram::ToSvgRepresentation() const {
  // 1200 and 800 are chosen for values to be compatible with other applications
  // that use SVG file format
  std::stringstream ss;
  ss << "<svg width=\"1200\" height=\"800\">";
  for (size_t i{0}; i < objects_.size(); ++i) {
    ss << objects_[i]->ToSvgRepresentation();
  }
  ss << "</svg>";

  return ss.str();
}

}  // namespace model
}  // namespace microvectoreditor
