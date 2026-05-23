#include <QInputDialog>
#include <QMouseEvent>
#include <memory>
#include <optional>
#include <utility>

#include "gui/canvas.h"
#include "gui/selection_box.h"
#include "gui/tool.h"
#include "model/objects/graphics_object.h"
#include "model/objects/text.h"

namespace microvectoreditor {
namespace gui {

void Canvas::mousePressEvent(QMouseEvent* event) {
  QPointF pos{event->localPos()};
  mouse_last_position_ = pos;

  if (selected_tool_ == Tool::kText) {
    // Handle text
    bool ok;
    QString input{QInputDialog::getText(
        this, "Text Tool", "Please enter text to insert:", QLineEdit::Normal,
        "", &ok)};

    if (ok && !input.isEmpty()) {
      auto new_object =
          std::make_unique<model::Text>(pos.x(), pos.y(), input.toStdString());
      diagram_.AddObject(std::move(new_object));
    }
  }

  if (selected_tool_ != Tool::kSelect) {
    drawing_start_ = pos;
    UpdatePreviewShape(pos);
    mouse_state_ = MouseState::kDrawing;
    Update();
    return;
  }

  std::optional<size_t> selected = diagram_.GetSelectedIndex();

  if (selected) {
    // Handle resize
    selection_box_.SetBoundingBox(
        diagram_.ObjectAt(selected.value()).GetBoundingBox());

    std::optional<ResizeHandle> handle{
        selection_box_.CheckResizeHandleHit(pos.x(), pos.y())};

    if (handle) {
      selection_box_.BeginResize(handle.value());
      diagram_.BeginResize();
      mouse_state_ = MouseState::kResizing;
      return;
    }
  }

  // Handle move
  std::optional<size_t> object_index = diagram_.ContainsPoint(pos.x(), pos.y());
  if (object_index) {
    diagram_.SelectObject(object_index.value());
    selection_box_.SetType(SelectionBoxType::kFull);
    diagram_.BeginMove();
    mouse_state_ = MouseState::kDragging;
  } else {
    diagram_.ClearSelection();
    selection_box_.SetType(SelectionBoxType::kNone);
    mouse_state_ = MouseState::kIdle;
  }

  Update();
}

}  // namespace gui
}  // namespace microvectoreditor
