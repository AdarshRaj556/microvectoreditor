#include "model/actions/change_style_action.h"

#include "model/diagram.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

ChangeStyleAction::ChangeStyleAction(Diagram& diagram, size_t object_index,
                                     const Style& before, const Style& after)
    : diagram_(diagram),
      object_index_(object_index),
      before_(before),
      after_(after) {}

void ChangeStyleAction::Execute() {
  // Use stored after style
  GraphicsObject& object{diagram_.ObjectAt(object_index_)};
  object.SetFillColour(after_.fill_colour);
  object.SetStrokeColour(after_.stroke_colour);
  object.SetStrokeWidth(after_.stroke_width);
}

void ChangeStyleAction::Unexecute() {
  // Use stored before style
  GraphicsObject& object{diagram_.ObjectAt(object_index_)};
  object.SetFillColour(before_.fill_colour);
  object.SetStrokeColour(before_.stroke_colour);
  object.SetStrokeWidth(before_.stroke_width);
}

}  // namespace model
}  // namespace microvectoreditor
