#ifndef MICROVECTOREDITOR_GUI_CANVAS_H_
#define MICROVECTOREDITOR_GUI_CANVAS_H_

#include <QWidget>
#include <memory>

#include "gui/selection_box.h"
#include "gui/tool.h"
#include "model/bounding_box.h"
#include "model/diagram.h"

namespace microvectoreditor {
namespace gui {

enum class MouseState { kIdle, kDragging, kResizing, kDrawing };

class Canvas : public QWidget {
  Q_OBJECT

 public:
  explicit Canvas(model::Diagram& diagram, QWidget* parent = nullptr);

  // Sets the selected tool to tool
  void SetTool(Tool tool);

  // Updates the canvas. Custom update handler to handle selection box changes
  void Update();

 protected:
  // Paint the diagram
  void paintEvent(QPaintEvent* event) override;

  // Mouse events
  void mousePressEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;

 private:
  MouseState mouse_state_{MouseState::kIdle};
  QPointF mouse_last_position_;
  SelectionBox selection_box_;

  Tool selected_tool_{Tool::kSelect};

  QPointF drawing_start_;
  model::BoundingBox preview_box_;
  std::unique_ptr<model::GraphicsObject> preview_shape_;

  model::Diagram& diagram_;

  // Updates the state of the selection box
  void UpdateSelectionBox();

  // Updates the shape currently being drawing
  void UpdatePreviewShape(QPointF current_pos);
};

}  // namespace gui
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_GUI_CANVAS_H_
