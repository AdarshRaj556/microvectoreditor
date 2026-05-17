#include "core/parser/scanner.h"

#include <string>

#include "core/parser/token_defs.h"
#include "core/serialization/xml_escape.h"

namespace microvectoreditor {
namespace parser {

Scanner::Scanner(InputBuffer& input_buffer)
    : input_(input_buffer), mode_(ScannerMode::kContentMode) {
  input_buffer.ConsumeWhitespace();  // skip initial whitespace
}

Token Scanner::NextToken() {
  if (input_.AtEof()) return {TokenType::kEndOfFile, ""};  // EOF token
  return mode_ == ScannerMode::kContentMode ? NextContent() : NextMarkup();
}

Token Scanner::NextContent() {
  if (input_.AtEof()) return {TokenType::kEndOfFile, ""};  // Check for EOF
  if (input_.CurChar() == '<') {
    mode_ = ScannerMode::kMarkupMode;

    // Token might be kClosingTagOpen ("</"). Check for that.
    input_.Consume();
    input_.ConsumeWhitespace();
    if (input_.LookingAt("/")) {
      input_.Consume();
      return {TokenType::kClosingTagOpen, "</"};
    }

    return {TokenType::kAngleBracketOpen, "<"};
  }

  // Content mode lasts until start of new tag is encountered.
  std::string content{input_.ConsumeUntil("<")};
  return {TokenType::kContent, serialization::DecodeEntities(content)};
}

Token Scanner::NextMarkup() {
  input_.ConsumeWhitespace();  // markup mode. skip whitespace

  // Might have reached EOF
  if (input_.AtEof()) return {TokenType::kEndOfFile, ""};

  char c{input_.CurChar()};
  if (c == '>') {
    input_.Consume();  // End of current tag. Switch to content mode
    mode_ = ScannerMode::kContentMode;
    return {TokenType::kAngleBracketClose, ">"};
  } else if (c == '=') {
    input_.Consume();
    return {TokenType::kEqualSign, "="};
  } else if (c == '"' || c == '\'') {
    return ReadLiteral();  // Read the literal. c is NOT consumed here.
  } else if (c == '/') {
    // kEmptyTagClose ("/>") case. If ">" is not encountered, invalid token
    // handle spaces between / and >
    input_.Consume();
    input_.ConsumeWhitespace();

    if (input_.LookingAt(">")) {
      // End of current tag. Switch to content mode.
      input_.Consume();
      mode_ = ScannerMode::kContentMode;
      return {TokenType::kEmptyTagClose, "/>"};
    }

    return {TokenType::kInvalidToken, "Unexpected / inside markup"};
  } else {
    // Everything else is a name
    return ReadName();
  }
}

Token Scanner::ReadName() {
  std::string name{input_.ConsumeUntil(" \r\n\t/='\">")};
  return {GetNameTokenType(name), name};
}

Token Scanner::ReadLiteral() {
  std::string quot{input_.CurChar()};  // Get type of quote (single or double)
  input_.Consume();                    // consume quot

  std::string literal_contents{input_.ConsumeUntil(quot)};

  if (input_.AtEof()) {
    // EOF reached before corresponding closing quote
    return {TokenType::kInvalidToken, "Unterminated string literal"};
  }

  input_.Consume();  // consume quot
  return {TokenType::kStringLiteral, literal_contents};
}

}  // namespace parser
}  // namespace microvectoreditor
