
#include <QInputDialog>
#include <QMouseEvent>
#include <QPainter>
#include <QWidget>
#include <algorithm>
#include <memory>
#include <utility>

#include "gui/canvas.h"
#include "gui/tool.h"
#include "model/objects/circle.h"
#include "model/objects/freehand.h"
#include "model/objects/hexagon.h"
#include "model/objects/line.h"
#include "model/objects/rectangle.h"

namespace microvectoreditor {
namespace gui {

void Canvas::UpdatePreviewShape(QPointF current_pos) {
  double x1{drawing_start_.x()};
  double x2{current_pos.x()};
  double y1{drawing_start_.y()};
  double y2{current_pos.y()};

  if (selected_tool_ == Tool::kRectangle) {
    if (x1 > x2) std::swap(x1, x2);
    if (y1 > y2) std::swap(y1, y2);

    preview_shape_ =
        std::make_unique<model::Rectangle>(x1, y1, x2 - x1, y2 - y1);

    return;
  }

  if (selected_tool_ == Tool::kRoundedRectangle) {
    if (x1 > x2) std::swap(x1, x2);
    if (y1 > y2) std::swap(y1, y2);

    double radius{std::min(x2 - x1, y2 - y1) / 5.0};  // Gives nice rectangle
    preview_shape_ = std::make_unique<model::Rectangle>(
        x1, y1, x2 - x1, y2 - y1, radius, radius);
    return;
  }

  if (selected_tool_ == Tool::kCircle) {
    double radius{QLineF(current_pos, drawing_start_).length()};

    preview_shape_ = std::make_unique<model::Circle>(
        drawing_start_.x(), drawing_start_.y(), radius);
    return;
  }

  if (selected_tool_ == Tool::kLine) {
    preview_shape_ = std::make_unique<model::Line>(x1, y1, x2, y2);
    return;
  }

  if (selected_tool_ == Tool::kHexagon) {
    preview_shape_ = std::make_unique<model::Hexagon>(x1, y1, x2, y2);
    return;
  }

  if (selected_tool_ == Tool::kFreehand) {
    if (!preview_shape_) {
      preview_shape_ = std::make_unique<model::Freehand>();
    }

    // Continuously add points to shape
    static_cast<model::Freehand*>(preview_shape_.get())->AddPoint(x2, y2);
  }
}

}  // namespace gui
}  // namespace microvectoreditor
