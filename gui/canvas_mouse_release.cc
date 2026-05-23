#include <QInputDialog>
#include <QMouseEvent>
#include <QPainter>
#include <QWidget>
#include <memory>
#include <utility>

#include "gui/canvas.h"
#include "gui/selection_box.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace gui {

void Canvas::mouseReleaseEvent(QMouseEvent* event) {
  if (mouse_state_ == MouseState::kDragging ||
      mouse_state_ == MouseState::kResizing) {
    // Select Tool
    diagram_.CommitAction();
    mouse_state_ = MouseState::kIdle;
    selection_box_.EndResize();
    Update();
    return;
  }

  if (mouse_state_ == MouseState::kDrawing) {
    // Drawing complete
    if (!preview_shape_) return;

    QPointF pos = event->localPos();
    mouse_state_ = MouseState::kIdle;

    if (QLineF(drawing_start_, pos).length() <= 1.0) {
      preview_shape_.reset();
      Update();
      return;
    }

    std::unique_ptr<model::GraphicsObject> new_object =
        std::move(preview_shape_);

    diagram_.AddObject(std::move(new_object));
    selection_box_.SetType(SelectionBoxType::kFull);
    Update();
  }
}

}  // namespace gui
}  // namespace microvectoreditor
