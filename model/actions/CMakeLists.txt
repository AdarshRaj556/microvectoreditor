add_library(model_actions
  move_action.cc
  resize_action.cc
  create_action.cc
  delete_action.cc
  change_style_action.cc
)

target_link_libraries(model_actions
  PUBLIC
    model
    Qt5::Widgets
)
