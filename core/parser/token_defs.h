#ifndef MICROVECTOREDITOR_CORE_PARSER_TOKEN_DEFS_H_
#define MICROVECTOREDITOR_CORE_PARSER_TOKEN_DEFS_H_

#include <string>

namespace microvectoreditor {
namespace parser {

enum class TokenType {
  kEndOfFile,  // End of file token

  // Markup-content delimiters
  kAngleBracketOpen,   // '<'
  kClosingTagOpen,     // "</". Whitespace allowed between < and /
  kAngleBracketClose,  // '>'
  kEmptyTagClose,  // "/>". Used in XML to close an empty tag (which contains no
                   // content)

  // Names (tag names or attribute names) inside markup
  // Cannot contain whitespace, /, ", ', > or =
  kName,
  kSvg,        // "svg"
  kRectangle,  // "rect"
  kCircle,     // "circle"
  kLine,       // "line"
  kHexagon,    // "polygon"
  kFreehand,   // "polyline"
  kText,       // "text"

  kEqualSign,      // "="
  kStringLiteral,  // "[^"]*" or '[^']*', i.e. anything enclosed in double or
                   // single quotes

  kContent,  // Anything in content mode. Must not contain "<".

  kInvalidToken  // Invalid token
};

struct Token {
  TokenType type;
  std::string
      value;  // normalised value, not as it appears in the input. For
              // example, the entities in the content will be converted
              // to what they represent. See serialization for more information
};

// Helper function to check the type of the current name token
// Example "svg" is of type kSvg
TokenType GetNameTokenType(const std::string& name);

}  // namespace parser
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_CORE_PARSER_TOKEN_DEFS_H_
