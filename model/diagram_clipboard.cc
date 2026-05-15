#include <QPainter>
#include <memory>
#include <optional>

#include "model/diagram.h"
#include "model/objects/graphics_object.h"

// Provides clipboard implementation
namespace microvectoreditor {
namespace model {

void Diagram::CopySelected() {
  if (!selected_index_) return;  // should not happen

  // Store in copied_element_
  copied_element_ = objects_[selected_index_.value()]->Clone();
}

void Diagram::CutSelected() {
  if (!selected_index_) return;  // should not happen

  // Store in copied element
  copied_element_ = objects_[selected_index_.value()]->Clone();

  // Delete the selection after storing
  DeleteSelected();
}

void Diagram::Paste() {
  if (!copied_element_) return;  // should not happen

  // Paste in the previous location shifted by (10, 10)
  // This makes it apparent to the user that a paste has happened
  copied_element_->Move(10, 10);

  // Since the user might paste multiple times, it is necessary to clone the
  // copied element
  AddObject(copied_element_->Clone());

  // If the user is using select tool, select the object just made
  if (selected_index_) SelectObject(objects_.size() - 1);
}

// Clipboard status
bool Diagram::PasteEnabled() { return copied_element_ != nullptr; }

}  // namespace model
}  // namespace microvectoreditor
