#include <cmath>
#include <string>

#include "core/parser/svg_parser.h"
#include "core/parser/token_defs.h"

namespace microvectoreditor {
namespace parser {

bool SvgParser::ParseDocument() {
  // Document -> SvgElem EOF
  if (!ParseRootElem()) return false;
  if (!Match(TokenType::kEndOfFile)) return false;
  return true;
}

bool SvgParser::ParseRootElem() {
  // RootElem -> '<' SVG AttributeList '>' ElementList '</' SVG '>'
  if (!Match(TokenType::kAngleBracketOpen)) return false;
  if (!Match(TokenType::kSvg)) return false;
  if (!ParseAttributeList()) return false;
  if (!Match(TokenType::kAngleBracketClose)) return false;
  if (!ParseElementList()) return false;
  if (!Match(TokenType::kClosingTagOpen)) return false;
  if (!Match(TokenType::kSvg)) return false;
  if (!Match(TokenType::kAngleBracketClose)) return false;

  return true;
}

bool SvgParser::ParseElementList() {
  // ElementList -> CONTENT ElementList | Element ElementList | epsilon
  if (current_token_.type == TokenType::kClosingTagOpen)
    return true;  // epsilon production

  if (current_token_.type == TokenType::kContent) {
    Consume();  // ignore content in ElementList
    return ParseElementList();
  }

  if (!ParseElement()) return false;
  if (!ParseElementList()) return false;
  return true;
}

bool SvgParser::ParseElement() {
  // Element -> '<' GraphicObject
  // GraphicObject -> Rectangle | Circle | Line | Hexagon | Freehand | Text
  if (!Match(TokenType::kAngleBracketOpen)) return false;

  switch (current_token_.type) {
    case TokenType::kRectangle:
      return ParseRectangle();
    case TokenType::kCircle:
      return ParseCircle();
    case TokenType::kLine:
      return ParseLine();
    case TokenType::kHexagon:
      return ParseHexagon();
    case TokenType::kFreehand:
      return ParseFreehand();
    case TokenType::kText:
      return ParseText();
    default:
      return false;
  }
}

bool SvgParser::ParseAttributeList() {
  // AttributeList -> Attribute AttributeList | epsilon
  current_attributes_.clear();
  return ParseAttributeListHelper();
}

bool SvgParser::ParseAttributeListHelper() {
  if (current_token_.type == TokenType::kAngleBracketClose ||
      current_token_.type == TokenType::kEmptyTagClose)
    return true;  // epsilon production

  if (!ParseAttribute()) return false;
  return ParseAttributeListHelper();
}

bool SvgParser::ParseAttribute() {
  // Attribute -> NAME '=' LITERAL
  std::string name{current_token_.value};
  if (!Match(TokenType::kName)) return false;
  if (!Match(TokenType::kEqualSign)) return false;
  std::string value{current_token_.value};
  if (!Match(TokenType::kStringLiteral)) return false;

  current_attributes_[name] = value;
  return true;
}

}  // namespace parser
}  // namespace microvectoreditor
