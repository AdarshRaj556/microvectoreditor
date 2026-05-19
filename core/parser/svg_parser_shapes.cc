#include <cmath>
#include <memory>
#include <utility>

#include "core/parser/svg_parser.h"
#include "core/parser/token_defs.h"
#include "model/objects/circle.h"
#include "model/objects/freehand.h"
#include "model/objects/hexagon.h"
#include "model/objects/line.h"
#include "model/objects/rectangle.h"

namespace microvectoreditor {
namespace parser {

bool SvgParser::ParseRectangle() {
  // Rectangle -> RECTANGLE AttributeList '/>'
  if (!Match(TokenType::kRectangle)) return false;
  if (!ParseAttributeList()) return false;

  auto object{std::make_unique<model::Rectangle>(  // Make Rectangle
      GetDouble(current_attributes_["x"], 0.0),
      GetDouble(current_attributes_["y"], 0.0),
      GetDouble(current_attributes_["width"], 0.0),
      GetDouble(current_attributes_["height"], 0.0),
      GetDouble(current_attributes_["rx"], 0.0),
      GetDouble(current_attributes_["ry"], 0.0))};
  current_diagram_->InsertObjectAt(current_diagram_->GetNumberOfObjects(),
                                   ApplyStyle(std::move(object)));

  if (!Match(TokenType::kEmptyTagClose)) return false;
  return true;
}

bool SvgParser::ParseCircle() {
  // Circle -> CIRCLE AttributeList '/>'
  if (!Match(TokenType::kCircle)) return false;
  if (!ParseAttributeList()) return false;

  auto object{std::make_unique<model::Circle>(  // Make Circle
      GetDouble(current_attributes_["cx"], 0.0),
      GetDouble(current_attributes_["cy"], 0.0),
      GetDouble(current_attributes_["r"], 0.0))};
  current_diagram_->InsertObjectAt(current_diagram_->GetNumberOfObjects(),
                                   ApplyStyle(std::move(object)));

  if (!Match(TokenType::kEmptyTagClose)) return false;
  return true;
}

bool SvgParser::ParseLine() {
  // Line -> LINE AttributeList '/>'
  if (!Match(TokenType::kLine)) return false;
  if (!ParseAttributeList()) return false;

  auto object{std::make_unique<model::Line>(  // Make line
      GetDouble(current_attributes_["x1"], 0.0),
      GetDouble(current_attributes_["y1"], 0.0),
      GetDouble(current_attributes_["x2"], 0.0),
      GetDouble(current_attributes_["y2"], 0.0))};
  current_diagram_->InsertObjectAt(current_diagram_->GetNumberOfObjects(),
                                   ApplyStyle(std::move(object)));

  if (!Match(TokenType::kEmptyTagClose)) return false;
  return true;
}

bool SvgParser::ParseHexagon() {
  // Hexagon -> HEXAGON AttributeList '/>'
  if (!Match(TokenType::kHexagon)) return false;
  if (!ParseAttributeList()) return false;

  auto object{std::make_unique<model::Hexagon>(  // Make Hexagon
      GetPoints(current_attributes_["points"]))};
  current_diagram_->InsertObjectAt(current_diagram_->GetNumberOfObjects(),
                                   ApplyStyle(std::move(object)));

  if (!Match(TokenType::kEmptyTagClose)) return false;
  return true;
}

bool SvgParser::ParseFreehand() {
  // Freehand -> FREEHAND AttributeList '/>'
  if (!Match(TokenType::kFreehand)) return false;
  if (!ParseAttributeList()) return false;

  auto object{std::make_unique<model::Freehand>(  // Make Freehand
      GetPoints(current_attributes_["points"]))};
  current_diagram_->InsertObjectAt(current_diagram_->GetNumberOfObjects(),
                                   ApplyStyle(std::move(object)));

  if (!Match(TokenType::kEmptyTagClose)) return false;
  return true;
}

}  // namespace parser
}  // namespace microvectoreditor
