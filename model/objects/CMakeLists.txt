add_library(model_objects
  graphics_object.cc
  rectangle.cc
  circle.cc
  line.cc
  hexagon.cc
  freehand.cc
  text.cc
)

target_link_libraries(model_objects
  PUBLIC
    model
    Qt5::Widgets
)
