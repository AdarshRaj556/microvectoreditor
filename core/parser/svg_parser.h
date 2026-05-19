#ifndef MICROVECTOREDITOR_CORE_PARSER_SVG_PARSER_H_
#define MICROVECTOREDITOR_CORE_PARSER_SVG_PARSER_H_

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "core/parser/scanner.h"
#include "core/parser/token_defs.h"
#include "model/diagram.h"
#include "model/point.h"

namespace microvectoreditor {
namespace parser {

class SvgParser {
 public:
  explicit SvgParser(Scanner& scanner);

  // Returns the diagram obtained on parsing the SVG file passed through
  // scanner. If an error is encounter during parsing, returns the diagram
  // computed upto that point.
  // The grammar for this parser is given in core/parser/README_grammar.txt
  std::unique_ptr<model::Diagram> Parse();

 private:
  Scanner& scanner_;
  Token current_token_;
  std::unique_ptr<model::Diagram> current_diagram_;
  std::map<std::string, std::string> current_attributes_;

  // Tries to match the type of current_token_ with token_type. Consumes the
  // current token if matched
  bool Match(TokenType token_type);

  // Parses the SVG document. This is the starting point of the parser.
  bool ParseDocument();

  // Tries to expand SvgElem non-terminal
  bool ParseRootElem();

  // Tries to expand ElementList non-terminal
  bool ParseElementList();

  // Tries to expand Element non-terminal
  bool ParseElement();

  // Parse various GraphicsObjects and add them to the current diagram.
  bool ParseRectangle();
  bool ParseCircle();
  bool ParseLine();
  bool ParseHexagon();
  bool ParseFreehand();
  bool ParseText();

  // Parse Attributes.

  // Tries to expand AttributeList non-terminal
  bool ParseAttributeList();

  // Tries to expand Attribute non-terminal
  bool ParseAttribute();

  // Helper for ParseAttributeList. Does the actual recursive parsing of
  // AttributeList
  bool ParseAttributeListHelper();

  // Applies fill and stroke styles to object using current_attributes_ and
  // returns the modified object
  std::unique_ptr<model::GraphicsObject> ApplyStyle(
      std::unique_ptr<model::GraphicsObject> object);

  // Consumes the current token and move to the next token
  void Consume();

  // Helpers

  // Converts points_string to a vector of Points
  std::vector<model::Point> GetPoints(const std::string& points_string);

  // Converts str to a double. Returns default_val if the conversion is
  // unsuccessful.
  double GetDouble(const std::string& str, double default_val);
};

}  // namespace parser
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_CORE_PARSER_SVG_PARSER_H_
