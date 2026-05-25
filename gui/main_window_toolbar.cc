#include <string>

#include "gui/canvas.h"
#include "gui/main_window.h"
#include "gui/tool.h"

namespace microvectoreditor {
namespace gui {

void MainWindow::CreateTool(const std::string& name, Tool tool,
                            QToolBar* toolbar, QActionGroup* group) {
  QAction* action{toolbar->addAction(QString::fromStdString(name))};

  action->setCheckable(true);
  group->addAction(action);

  connect(action, &QAction::triggered, this,
          [this, tool]() { canvas_->SetTool(tool); });

  // Select tool checked (selected) by default
  if (tool == Tool::kSelect) action->setChecked(true);
}

void MainWindow::CreateToolbar() {
  QToolBar* toolbar{new QToolBar("Tools", this)};

  // Position the toolbar to the left
  toolbar->setMovable(false);
  addToolBar(Qt::LeftToolBarArea, toolbar);

  // Only one tool can be selected at a time
  QActionGroup* group{new QActionGroup(this)};
  group->setExclusive(true);

  // Make various tools
  CreateTool("Select", Tool::kSelect, toolbar, group);
  CreateTool("Rectangle", Tool::kRectangle, toolbar, group);
  CreateTool("Rounded Rectangle", Tool::kRoundedRectangle, toolbar, group);
  CreateTool("Circle", Tool::kCircle, toolbar, group);
  CreateTool("Line", Tool::kLine, toolbar, group);
  CreateTool("Hexagon", Tool::kHexagon, toolbar, group);
  CreateTool("Freehand", Tool::kFreehand, toolbar, group);
  CreateTool("Text", Tool::kText, toolbar, group);
}

}  // namespace gui
}  // namespace microvectoreditor
