#ifndef MICROVECTOREDITOR_GUI_SELECTION_BOX_H_
#define MICROVECTOREDITOR_GUI_SELECTION_BOX_H_

#include <QPainter>
#include <optional>

#include "model/bounding_box.h"

namespace microvectoreditor {
namespace gui {

// Full is the selection box shown when object is selected. Weak selection box
// is shown on hover
enum class SelectionBoxType { kNone, kFull, kWeak };

// Four resize handles are supported
enum class ResizeHandle { kTopLeft, kTopRight, kBottomLeft, kBottomRight };

class SelectionBox {
 public:
  SelectionBox() = default;

  // Resizes selection box to box
  void SetBoundingBox(const model::BoundingBox& box);

  // Returns the bounding box of the selection box
  model::BoundingBox GetBoundingBox() const;

  // Checks whether (x, y) lies in a resize handle and if so, returns the resize
  // handle it lies in
  std::optional<ResizeHandle> CheckResizeHandleHit(double x, double y) const;

  // Provide dynamic Resize functionality
  void BeginResize(ResizeHandle handle);
  model::BoundingBox ResizeTo(double x, double y);
  void EndResize();

  // Set the selection box type
  void SetType(SelectionBoxType type);

  // Render the selection box according to its type
  void Render(QPainter& painter) const;

 private:
  // Chose resize handle half-size (10x10)
  static constexpr double kHandleSize{5.0};
  model::BoundingBox box_;
  SelectionBoxType type_{SelectionBoxType::kNone};

  std::optional<ResizeHandle> selected_handle_;

  // Checks whether resize handle at centered at (handle_x, handle_y) has been
  // hit
  bool HandleHit(double handle_x, double handle_y, double mouse_x,
                 double mouse_y) const;

  // Draws the handle at (x, y)
  void DrawHandle(double x, double y, QPainter& painter) const;
};

}  // namespace gui
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_GUI_SELECTION_BOX_H_
