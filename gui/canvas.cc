#include "gui/canvas.h"

#include <QInputDialog>
#include <QMouseEvent>
#include <QPainter>
#include <QWidget>
#include <memory>
#include <optional>

#include "gui/selection_box.h"
#include "gui/tool.h"
#include "model/objects/graphics_object.h"

// Core functions in canvas
namespace microvectoreditor {
namespace gui {

Canvas::Canvas(model::Diagram& diagram, QWidget* parent)
    : QWidget(parent), diagram_(diagram) {
  setMouseTracking(true);
}

void Canvas::Update() {
  UpdateSelectionBox();
  update();
}

void Canvas::SetTool(Tool tool) {
  // Update the selected tool
  selected_tool_ = tool;
  mouse_state_ = MouseState::kIdle;
  preview_shape_.reset();

  if (tool != Tool::kSelect) {
    diagram_.ClearSelection();
    Update();
  }
}

void Canvas::paintEvent(QPaintEvent*) {
  QPainter painter(this);
  painter.fillRect(rect(), Qt::white);
  painter.setRenderHint(QPainter::Antialiasing);

  diagram_.Render(painter);

  if (mouse_state_ == MouseState::kDrawing && preview_shape_) {
    preview_shape_->Render(painter);
  }

  if (selected_tool_ == Tool::kSelect) {
    selection_box_.Render(painter);
  }
}

void Canvas::UpdateSelectionBox() {
  // Update the state of selection box
  std::optional<size_t> selected = diagram_.GetSelectedIndex();
  if (!selected) {
    selection_box_.SetType(SelectionBoxType::kNone);
    return;
  }

  selection_box_.SetBoundingBox(
      diagram_.ObjectAt(selected.value()).GetBoundingBox());
  selection_box_.SetType(SelectionBoxType::kFull);
}

}  // namespace gui
}  // namespace microvectoreditor
