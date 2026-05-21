#include "gui/selection_box.h"

#include <QPainter>
#include <algorithm>
#include <cmath>
#include <optional>

#include "model/bounding_box.h"

namespace microvectoreditor {
namespace gui {

void SelectionBox::SetBoundingBox(const model::BoundingBox& box) { box_ = box; }

model::BoundingBox SelectionBox::GetBoundingBox() const { return box_; }

std::optional<ResizeHandle> SelectionBox::CheckResizeHandleHit(double x,
                                                               double y) const {
  if (HandleHit(box_.min_x, box_.min_y, x, y)) return ResizeHandle::kTopLeft;
  if (HandleHit(box_.max_x, box_.min_y, x, y)) return ResizeHandle::kTopRight;
  if (HandleHit(box_.min_x, box_.max_y, x, y)) return ResizeHandle::kBottomLeft;
  if (HandleHit(box_.max_x, box_.max_y, x, y))
    return ResizeHandle::kBottomRight;

  return std::nullopt;
}

void SelectionBox::BeginResize(ResizeHandle handle) {
  selected_handle_ = handle;
}

model::BoundingBox SelectionBox::ResizeTo(double x, double y) {
  model::BoundingBox new_box{box_};

  if (!selected_handle_) return new_box;

  switch (selected_handle_.value()) {
    // Clamp the resize; Do not allow the user to resize to dimensions less than
    // 1x1 as some shapes get weird at such low dimensions
    case ResizeHandle::kTopLeft:
      new_box.min_x = std::min(box_.max_x - 1.0, x);
      new_box.min_y = std::min(box_.max_y - 1.0, y);
      break;
    case ResizeHandle::kTopRight:
      new_box.max_x = std::max(box_.min_x + 1.0, x);
      new_box.min_y = std::min(box_.max_y - 1.0, y);
      break;
    case ResizeHandle::kBottomLeft:
      new_box.min_x = std::min(box_.max_x - 1.0, x);
      new_box.max_y = std::max(box_.min_y + 1.0, y);
      break;
    case ResizeHandle::kBottomRight:
      new_box.max_x = std::max(box_.min_x + 1.0, x);
      new_box.max_y = std::max(box_.min_y + 1.0, y);
      break;
  }

  return new_box;
}

void SelectionBox::EndResize() { selected_handle_ = std::nullopt; }

void SelectionBox::SetType(SelectionBoxType type) { type_ = type; }

void SelectionBox::Render(QPainter& painter) const {
  if (type_ == SelectionBoxType::kNone) return;

  // Weak hover box on hover (dotted line)
  painter.setPen(type_ == SelectionBoxType::kFull ? Qt::DashLine : Qt::DotLine);
  painter.setBrush(Qt::NoBrush);

  // Main box
  painter.drawRect(
      QRectF(box_.min_x, box_.min_y, box_.GetWidth(), box_.GetHeight()));

  if (type_ == SelectionBoxType::kWeak) return;  // No resize handles on hover

  painter.setPen(Qt::black);
  painter.setBrush(Qt::white);

  DrawHandle(box_.min_x, box_.min_y, painter);
  DrawHandle(box_.min_x, box_.max_y, painter);
  DrawHandle(box_.max_x, box_.min_y, painter);
  DrawHandle(box_.max_x, box_.max_y, painter);
}

bool SelectionBox::HandleHit(double handle_x, double handle_y, double mouse_x,
                             double mouse_y) const {
  return std::abs(handle_x - mouse_x) <= kHandleSize &&
         std::abs(handle_y - mouse_y) <= kHandleSize;
}

void SelectionBox::DrawHandle(double x, double y, QPainter& painter) const {
  painter.drawRect(QRectF(x - kHandleSize, y - kHandleSize, 2 * kHandleSize,
                          2 * kHandleSize));
}

}  // namespace gui
}  // namespace microvectoreditor
