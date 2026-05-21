add_library(gui
  main_window.cc
  main_window_toolbar.cc
  main_window_files.cc
  main_window_actions.cc
  canvas.cc
  canvas_mouse_press.cc
  canvas_mouse_move.cc
  canvas_mouse_release.cc
  canvas_preview_shape.cc
  selection_box.cc
)

target_include_directories(gui
  PUBLIC
    ${PROJECT_SOURCE_DIR}
)

target_link_libraries(gui
  PUBLIC
    Qt5::Widgets
    model
    core
)
