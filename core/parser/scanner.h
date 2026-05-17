#ifndef MICROVECTOREDITOR_CORE_PARSER_SCANNER_H_
#define MICROVECTOREDITOR_CORE_PARSER_SCANNER_H_

#include "core/parser/input_buffer.h"
#include "core/parser/token_defs.h"

namespace microvectoreditor {
namespace parser {

// Modes for the scanner/tokenizer. Markup mode is inside the angle brackets of
// the tags. Whitespace is ignored inside markup mode. Content mode is outside
// the angle brackets. Whitespace must be preserved here (otherwise user-entered
// text would look different on reloading the file).
enum class ScannerMode { kMarkupMode, kContentMode };

class Scanner {
 public:
  explicit Scanner(InputBuffer& input_buffer);

  // Get the next token.
  Token NextToken();

 private:
  InputBuffer& input_;
  ScannerMode mode_;

  // Get the next token while in content mode. Apply content mode semantics
  // (preserve whitespace) Next token may be an opening angle bracket, in which
  // case the scanner shifts to markup mode
  Token NextContent();

  // Get the next token while in markup mode. Apply markup mode semantics and
  // ignore whitespace except for separation of attributes/names.
  Token NextMarkup();

  // Read a string literal from the input buffer. To be called only in markup
  // mode.
  Token ReadLiteral();

  // Read a name (tag/attribute name) from the input buffer. To be called only
  // in markup mode. Names "svg", "text", "rect", etc. are treated as special in
  // this mode and their corresponding tokens are returned.
  Token ReadName();
};

}  // namespace parser
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_CORE_PARSER_SCANNER_H_
