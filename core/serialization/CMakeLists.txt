add_library(serialization
  xml_escape.cc
)

target_include_directories(serialization
  PUBLIC
    ${PROJECT_SOURCE_DIR}
)
