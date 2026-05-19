#include <cmath>
#include <memory>
#include <utility>

#include "core/parser/svg_parser.h"
#include "core/parser/token_defs.h"
#include "model/objects/text.h"

namespace microvectoreditor {
namespace parser {

bool SvgParser::ParseText() {
  // Text -> TEXT AttributeList '>' CONTENT '</' TEXT '>'
  if (!Match(TokenType::kText)) return false;
  if (!ParseAttributeList()) return false;
  if (!Match(TokenType::kAngleBracketClose)) return false;
  if (current_token_.type != TokenType::kContent) return false;

  // default font-size kept at 30.0 for visibility reasons
  auto object{std::make_unique<model::Text>(
      GetDouble(current_attributes_["x"], 0.0),
      GetDouble(current_attributes_["y"], 0.0), current_token_.value,
      GetDouble(current_attributes_["font-size"], 30.0))};

  current_diagram_->InsertObjectAt(current_diagram_->GetNumberOfObjects(),
                                   ApplyStyle(std::move(object)));

  Consume();
  if (!Match(TokenType::kClosingTagOpen)) return false;
  if (!Match(TokenType::kText)) return false;
  if (!Match(TokenType::kAngleBracketClose)) return false;

  return true;
}

}  // namespace parser
}  // namespace microvectoreditor
