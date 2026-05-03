add_library(model
  bounding_box.cc

  # Diagram
  diagram_core.cc
  diagram_object_access.cc
  diagram_selection.cc
  diagram_interaction.cc
  diagram_clipboard.cc
  diagram_history.cc
  diagram_style.cc
)

target_include_directories(model
  PUBLIC
    ${PROJECT_SOURCE_DIR}
)

add_subdirectory(objects)
add_subdirectory(actions)

target_link_libraries(model
  PUBLIC
    model_objects
    model_actions
    Qt5::Widgets
)
