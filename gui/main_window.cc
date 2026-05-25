#include <QColorDialog>
#include <QMainWindow>
#include <QTimer>

#include "gui/canvas.h"
#include "gui/main_window.h"
#include "model/diagram.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace gui {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), diagram_() {
  canvas_ = new Canvas(diagram_, this);

  setCentralWidget(canvas_);

  CreateToolbar();
  CreateActions();
  setWindowTitle("Untitled - Micro-Vector Editor");

  // Periodic timer to upadate the enabled/disabled state of various buttons
  QTimer* timer{new QTimer(this)};
  connect(timer, &QTimer::timeout, this, &MainWindow::UpdateButtons);

  timer->start(200);
}

void MainWindow::UpdateButtons() {
  std::optional<size_t> selected_index{diagram_.GetSelectedIndex()};
  bool selected{selected_index};

  for (QAction* a : selection_required_actions_) {
    a->setEnabled(selected);
  }

  undo_action_->setEnabled(diagram_.UndoEnabled());
  redo_action_->setEnabled(diagram_.RedoEnabled());
  paste_action_->setEnabled(diagram_.PasteEnabled());

  sw_double_spin_->setEnabled(selected);

  sw_double_spin_->blockSignals(true);  // To prevent cluttering undo stack
  sw_double_spin_->setValue(
      selected ? diagram_.ObjectAt(selected_index.value()).GetStrokeWidth()
               : 1.0);
  sw_double_spin_->blockSignals(false);

  sw_label_->setEnabled(selected);
}

// History
void MainWindow::Undo() {
  diagram_.Undo();
  canvas_->Update();
}

void MainWindow::Redo() {
  diagram_.Redo();
  canvas_->Update();
}

// Clipboard
void MainWindow::Copy() { diagram_.CopySelected(); }

void MainWindow::Cut() {
  diagram_.CutSelected();
  canvas_->Update();
}

void MainWindow::Paste() {
  diagram_.Paste();
  canvas_->Update();
}

// Style
void MainWindow::ChangeStrokeColour() {
  if (!diagram_.GetSelectedIndex()) return;
  QColor colour{QColorDialog::getColor(Qt::black, this, "Stroke Colour")};
  if (!colour.isValid()) return;
  diagram_.ChangeStrokeColourSelected(colour.name().toStdString());
  canvas_->Update();
}

void MainWindow::ChangeFillColour() {
  if (!diagram_.GetSelectedIndex()) return;
  QColor colour{QColorDialog::getColor(Qt::black, this, "Fill Colour")};
  if (!colour.isValid()) return;
  diagram_.ChangeFillColourSelected(colour.name().toStdString());
  canvas_->Update();
}

void MainWindow::ChangeStrokeWidth(double width) {
  if (!diagram_.GetSelectedIndex()) return;
  diagram_.ChangeStrokeWidthSelected(width);
  canvas_->Update();
}

}  // namespace gui
}  // namespace microvectoreditor
