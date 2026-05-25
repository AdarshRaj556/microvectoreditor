#include <QFileDialog>
#include <QTextStream>
#include <fstream>
#include <memory>
#include <string>
#include <utility>

#include "core/parser/input_buffer.h"
#include "core/parser/scanner.h"
#include "core/parser/svg_parser.h"
#include "gui/canvas.h"
#include "gui/main_window.h"
#include "model/diagram.h"

// Provides functions for interacting with files
namespace microvectoreditor {
namespace gui {

void MainWindow::ResetFile() {
  setWindowTitle("Untitled - Micro-Vector Editor");
  current_file_path_ = "";
  diagram_.Clear();
  canvas_->Update();
}

void MainWindow::SaveFile() {
  if (current_file_path_ == "") {
    SaveFileAs();  // No file to save, call save as
  } else {
    QFile file(QString::fromStdString(current_file_path_));
    if (!file.open(QFile::WriteOnly | QFile::Text)) return;

    setWindowTitle(
        QString::fromStdString(current_file_path_ + " - Micro-Vector Editor"));

    QTextStream out(&file);
    out << QString::fromStdString(diagram_.ToSvgRepresentation());

    file.close();
  }
}

void MainWindow::SaveFileAs() {
  QString save_file_name{QFileDialog::getSaveFileName(
      this, "Save As", "", "SVG (restricted subset) file (*.svg)")};

  if (save_file_name == "") return;

  current_file_path_ =
      (save_file_name.endsWith(".svg") ? save_file_name
                                       : save_file_name + ".svg")
          .toStdString();

  SaveFile();  // same as save file after file path is set
}

void MainWindow::OpenFile() {
  QString open_file_name{
      QFileDialog::getOpenFileName(this, "Open SVG (restricted subset) file",
                                   "", "SVG (restricted subset) file (*.svg)")};

  if (open_file_name == "") return;

  std::ifstream file(open_file_name.toStdString());
  if (!file.is_open()) return;

  // Use the parser
  parser::InputBuffer buffer{file};
  parser::Scanner scanner{buffer};
  parser::SvgParser parser{scanner};

  std::unique_ptr<model::Diagram> parsed = parser.Parse();
  if (!parsed) return;

  current_file_path_ = open_file_name.toStdString();
  setWindowTitle(
      QString::fromStdString(current_file_path_ + " - Micro-Vector Editor"));

  diagram_ = std::move(*parsed);

  canvas_->Update();
}

}  // namespace gui
}  // namespace microvectoreditor
