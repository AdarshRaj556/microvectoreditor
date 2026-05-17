add_library(parser
  token_defs.cc
  input_buffer.cc
  scanner.cc
  svg_parser.cc
  svg_parser_xml.cc
  svg_parser_shapes.cc
  svg_parser_text.cc
  svg_parser_utils.cc
)

target_include_directories(parser
  PUBLIC
    ${PROJECT_SOURCE_DIR}
)

target_link_libraries(parser
  PUBLIC
    serialization
)
