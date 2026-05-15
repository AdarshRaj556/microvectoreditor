#include <QPainter>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "model/actions/change_style_action.h"
#include "model/diagram.h"
#include "model/objects/graphics_object.h"

// This file provides methods which allows the user to change the fill and
// stroke (colour and width) of the selected object
namespace microvectoreditor {
namespace model {

// Helper function to create the style change action
void Diagram::ChangeStyleSelected(const Style& style) {
  if (!selected_index_) return;  // should not happen

  GraphicsObject& object{ObjectAt(selected_index_.value())};
  Style old_style{object.GetFillColour(), object.GetStrokeColour(),
                  object.GetStrokeWidth()};

  auto action = std::make_unique<ChangeStyleAction>(
      *this, selected_index_.value(), old_style, style);
  action->Execute();

  NewAction(std::move(action));
}

void Diagram::ChangeFillColourSelected(const std::string& fill_colour) {
  // Keep stroke colour and width, change fill colour
  if (!selected_index_) return;  // should not happen

  GraphicsObject& object{ObjectAt(selected_index_.value())};
  ChangeStyleSelected(
      {fill_colour, object.GetStrokeColour(), object.GetStrokeWidth()});
}

void Diagram::ChangeStrokeColourSelected(const std::string& stroke_colour) {
  // Keep fill colour and stroke width, change stroke colour
  if (!selected_index_) return;  // should not happen

  GraphicsObject& object{ObjectAt(selected_index_.value())};
  ChangeStyleSelected(
      {object.GetFillColour(), stroke_colour, object.GetStrokeWidth()});
}

void Diagram::ChangeStrokeWidthSelected(double stroke_width) {
  // Keep fill colour and stroke colour, change stroke width
  if (!selected_index_) return;  // should not happen

  GraphicsObject& object{ObjectAt(selected_index_.value())};
  ChangeStyleSelected(
      {object.GetFillColour(), object.GetStrokeColour(), stroke_width});
}

}  // namespace model
}  // namespace microvectoreditor
