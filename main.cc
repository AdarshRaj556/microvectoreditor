#include <QApplication>

#include "gui/main_window.h"

int main(int argc, char* argv[]) {
  // Referred from Qt Website
  QApplication micro_vector_editor(argc, argv);

  microvectoreditor::gui::MainWindow window;

  // Show window in maximised state
  window.setWindowState(Qt::WindowMaximized);
  window.show();

  return micro_vector_editor.exec();
}
