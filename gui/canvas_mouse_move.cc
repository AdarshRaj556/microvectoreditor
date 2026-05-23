#include <QInputDialog>
#include <QMouseEvent>
#include <QPainter>
#include <QWidget>
#include <optional>

#include "gui/canvas.h"
#include "gui/selection_box.h"
#include "model/bounding_box.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace gui {

void Canvas::mouseMoveEvent(QMouseEvent* event) {
  QPointF pos = event->localPos();

  // Drawing
  if (mouse_state_ == MouseState::kDrawing) {
    UpdatePreviewShape(pos);
    Update();
    return;
  }

  // Select tool - Moving
  if (mouse_state_ == MouseState::kDragging) {
    double dx{pos.x() - mouse_last_position_.x()};
    double dy{pos.y() - mouse_last_position_.y()};

    diagram_.MoveSelected(dx, dy);

    mouse_last_position_ = pos;
    Update();
    return;
  }

  // Select tool - Resizing
  if (mouse_state_ == MouseState::kResizing) {
    model::BoundingBox new_box{selection_box_.ResizeTo(pos.x(), pos.y())};
    selection_box_.SetBoundingBox(new_box);

    diagram_.ResizeSelected(new_box);
    Update();
    return;
  }

  // Selection box
  if (!diagram_.GetSelectedIndex() && mouse_state_ == MouseState::kIdle) {
    std::optional<size_t> hover_index{diagram_.ContainsPoint(pos.x(), pos.y())};
    if (hover_index) {
      selection_box_.SetType(SelectionBoxType::kWeak);
      selection_box_.SetBoundingBox(
          diagram_.ObjectAt(hover_index.value()).GetBoundingBox());
    } else {
      selection_box_.SetType(SelectionBoxType::kNone);
    }
  }

  update();
}

}  // namespace gui
}  // namespace microvectoreditor
