#ifndef MICROVECTOREDITOR_MODEL_DIAGRAM_H_
#define MICROVECTOREDITOR_MODEL_DIAGRAM_H_

#include <cstddef>
#include <memory>
#include <optional>
#include <stack>
#include <string>
#include <vector>

#include "model/actions/action.h"
#include "model/actions/style.h"
#include "model/bounding_box.h"
#include "model/objects/graphics_object.h"
namespace microvectoreditor {
namespace model {

enum class OngoingAction { kNone, kMove, kResize };
class Diagram {  // Interface between GUI and parser
 public:
  Diagram() = default;

  // Low level object access
  size_t GetNumberOfObjects() const;
  const GraphicsObject& ObjectAt(size_t object_index) const;
  GraphicsObject& ObjectAt(size_t object_index);
  std::unique_ptr<GraphicsObject> RemoveObjectAt(size_t index);
  void InsertObjectAt(size_t index, std::unique_ptr<GraphicsObject> object);

  // Create/Delete actions
  void AddObject(std::unique_ptr<GraphicsObject> object);
  void DeleteSelected();

  // Move/Resize (interaction) Actions
  void BeginMove();
  void MoveSelected(double dx, double dy);
  void BeginResize();
  void ResizeSelected(const BoundingBox& box);
  void CommitAction();

  // Selection actions
  // Returns the index of the object containing (x, y) if found
  std::optional<size_t> ContainsPoint(double x, double y);
  void SelectObject(size_t object_index);
  void ClearSelection();
  std::optional<size_t> GetSelectedIndex() const;

  // Style actions
  void ChangeFillColourSelected(const std::string& fill_colour);
  void ChangeStrokeColourSelected(const std::string& stroke_colour);
  void ChangeStrokeWidthSelected(double stroke_width);

  // Cut/Copy/Paste (clipboard) actions
  void CopySelected();
  void CutSelected();
  void Paste();
  bool PasteEnabled();

  // Undo/Redo (history) actions
  void Undo();
  void Redo();
  bool UndoEnabled();
  bool RedoEnabled();

  // Clears the diagram/canvas and resets its state. Preserves clipboard
  void Clear();

  // Converts the entire document to SVG
  std::string ToSvgRepresentation() const;

  // Renders the entire document to painter
  void Render(QPainter& painter) const;

 private:
  std::vector<std::unique_ptr<GraphicsObject>> objects_;
  std::optional<size_t> selected_index_;
  OngoingAction ongoing_action_{OngoingAction::kNone};

  std::stack<std::unique_ptr<Action>> undo_stack_;
  std::stack<std::unique_ptr<Action>> redo_stack_;

  std::unique_ptr<GraphicsObject> copied_element_;

  // Interaction state
  BoundingBox before_box_;
  double current_dx_{0.0};
  double current_dy_{0.0};
  bool selected_modified_{false};

  // Perform a new action (not undo/redo). Clears the redo stack
  void NewAction(std::unique_ptr<Action> action);

  // Change the style of selected object
  void ChangeStyleSelected(const Style& style);
};
}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_DIAGRAM_H_
