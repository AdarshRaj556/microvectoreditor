#ifndef MICROVECTOREDITOR_GUI_MAIN_WINDOW_H_
#define MICROVECTOREDITOR_GUI_MAIN_WINDOW_H_

#include <QAction>
#include <QLabel>
#include <QMainWindow>
#include <QSpinBox>
#include <QToolBar>
#include <QWidget>
#include <string>
#include <vector>

#include "gui/canvas.h"
#include "gui/tool.h"
#include "model/diagram.h"

namespace microvectoreditor {
namespace gui {

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(QWidget* parent = nullptr);

 private:
  model::Diagram diagram_;
  Canvas* canvas_;
  std::string current_file_path_;

  // Actions which require selection; disabled when no object is selected
  std::vector<QAction*> selection_required_actions_;
  QAction* undo_action_;
  QAction* redo_action_;
  QAction* paste_action_;

  // Label and box for stroke width
  QLabel* sw_label_;
  QDoubleSpinBox* sw_double_spin_;

  // Main toolbar actions
  void CreateTool(const std::string& name, Tool tool, QToolBar* toolbar,
                  QActionGroup* group);
  void CreateToolbar();

  // Creates File, Edit and Style actions
  void CreateActions();

  // Auxiliary toolbar and menu actions
  void CreateFileActions(QToolBar* toolbar);
  void CreateEditActions(QToolBar* toolbar);
  void CreateStyleActions(QToolBar* toolbar);

  // Update the state of buttons in auxiliary toolbar
  void UpdateButtons();

  // Diagram/canvas interaction functions
  void Undo();
  void Redo();
  void Cut();
  void Copy();
  void Paste();
  void ChangeFillColour();
  void ChangeStrokeColour();
  void ChangeStrokeWidth(double width);

  // File actions
  void ResetFile();
  void SaveFile();
  void SaveFileAs();
  void OpenFile();
};

}  // namespace gui
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_GUI_MAIN_WINDOW_H_
