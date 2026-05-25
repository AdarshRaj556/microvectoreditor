#include <QAction>
#include <QColorDialog>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QMenuBar>
#include <vector>

#include "gui/main_window.h"

namespace microvectoreditor {
namespace gui {
void MainWindow::CreateActions() {
  // Auxiliary toolbar for actions
  QToolBar* aux_toolbar{new QToolBar("Auxiliary Tools", this)};
  aux_toolbar->setMovable(false);
  addToolBar(Qt::TopToolBarArea, aux_toolbar);

  CreateFileActions(aux_toolbar);
  CreateEditActions(aux_toolbar);
  CreateStyleActions(aux_toolbar);
}

void MainWindow::CreateFileActions(QToolBar* toolbar) {
  // File actions (Save as is not added to aux_toolbar)
  QAction* new_action{toolbar->addAction("New")};
  QAction* open_action{toolbar->addAction("Open")};
  QAction* save_action{toolbar->addAction("Save")};

  connect(new_action, &QAction::triggered, this, &MainWindow::ResetFile);
  connect(open_action, &QAction::triggered, this, &MainWindow::OpenFile);
  connect(save_action, &QAction::triggered, this, &MainWindow::SaveFile);

  QMenu* file_menu{menuBar()->addMenu("File")};
  file_menu->addAction(new_action);
  file_menu->addAction(open_action);
  file_menu->addAction(save_action);
  QAction* save_as_action{file_menu->addAction("Save As...")};
  QAction* close_action{file_menu->addAction("Close")};

  connect(save_as_action, &QAction::triggered, this, &MainWindow::SaveFileAs);
  connect(close_action, &QAction::triggered, this, &MainWindow::ResetFile);
}

void MainWindow::CreateEditActions(QToolBar* toolbar) {
  // Undo/Redo/Cut/Copy/Paste actions
  undo_action_ = toolbar->addAction("Undo");
  redo_action_ = toolbar->addAction("Redo");

  connect(undo_action_, &QAction::triggered, this, &MainWindow::Undo);
  connect(redo_action_, &QAction::triggered, this, &MainWindow::Redo);

  QAction* cut_action{toolbar->addAction("Cut")};
  QAction* copy_action{toolbar->addAction("Copy")};
  paste_action_ = toolbar->addAction("Paste");

  connect(cut_action, &QAction::triggered, this, &MainWindow::Cut);
  connect(copy_action, &QAction::triggered, this, &MainWindow::Copy);
  connect(paste_action_, &QAction::triggered, this, &MainWindow::Paste);

  selection_required_actions_.push_back(cut_action);
  selection_required_actions_.push_back(copy_action);

  QMenu* edit_menu{menuBar()->addMenu("Edit")};
  edit_menu->addAction(undo_action_);
  edit_menu->addAction(redo_action_);
  edit_menu->addAction(cut_action);
  edit_menu->addAction(copy_action);
  edit_menu->addAction(paste_action_);
}

void MainWindow::CreateStyleActions(QToolBar* toolbar) {
  // Fill/Stroke actions
  QAction* fc_action{toolbar->addAction("Change Fill Colour")};
  QAction* sc_action{toolbar->addAction("Change Stroke Colour")};

  sw_label_ = new QLabel("Change stroke width: ", this);
  toolbar->addWidget(sw_label_);

  sw_double_spin_ = new QDoubleSpinBox(this);
  sw_double_spin_->setRange(0.0, 100.0);
  sw_double_spin_->setSingleStep(1.0);
  sw_double_spin_->setDecimals(1);
  sw_double_spin_->setValue(1.0);  // default stroke width

  toolbar->addWidget(sw_double_spin_);

  connect(sw_double_spin_, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
          this, &MainWindow::ChangeStrokeWidth);
  connect(fc_action, &QAction::triggered, this, &MainWindow::ChangeFillColour);
  connect(sc_action, &QAction::triggered, this,
          &MainWindow::ChangeStrokeColour);

  // Selection is required for fill and stroke
  selection_required_actions_.push_back(fc_action);
  selection_required_actions_.push_back(sc_action);
}

}  // namespace gui
}  // namespace microvectoreditor
