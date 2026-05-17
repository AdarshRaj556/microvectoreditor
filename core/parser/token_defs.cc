#include "core/parser/token_defs.h"

#include <string>

namespace microvectoreditor {
namespace parser {

TokenType GetNameTokenType(const std::string& name) {
  // Helper to parse special names
  if (name == "svg") {
    return TokenType::kSvg;
  } else if (name == "rect") {
    return TokenType::kRectangle;
  } else if (name == "circle") {
    return TokenType::kCircle;
  } else if (name == "line") {
    return TokenType::kLine;
  } else if (name == "polygon") {
    return TokenType::kHexagon;
  } else if (name == "polyline") {
    return TokenType::kFreehand;
  } else if (name == "text") {
    return TokenType::kText;
  } else {
    return TokenType::kName;
  }
}

}  // namespace parser
}  // namespace microvectoreditor
