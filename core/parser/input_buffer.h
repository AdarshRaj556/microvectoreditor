#ifndef MICROVECTOREDITOR_CORE_PARSER_INPUT_BUFFER_H_
#define MICROVECTOREDITOR_CORE_PARSER_INPUT_BUFFER_H_

#include <cstddef>
#include <deque>
#include <istream>
#include <string>

namespace microvectoreditor {
namespace parser {

class InputBuffer {
 public:
  explicit InputBuffer(std::istream& input_stream);

  // Returns the character at the current position of the input
  char CurChar();

  // Moves the input postion ahead by n characters
  void Consume(size_t n = 1);

  // Consumes until the next non-whitespace characters (or EOF)
  void ConsumeWhitespace();

  // Consumes until a character c in chars is encountered and returns the
  // consumed string.
  // Does NOT consume c
  std::string ConsumeUntil(const std::string& chars);

  // Checks whether s is a prefix of the input at the current position
  // Example: If the input file is 'abcdef' and the current position is at d,
  // LookingAt("de") or LookingAt("def") would return true but LookingAt("cde")
  // or LookingAt("defg") would return false
  bool LookingAt(const std::string& s);

  // Checks whether we are at the End of File
  bool AtEof();

 private:
  std::istream& input_;

  // Buffer for the istream input
  std::deque<char> buffer_;

  // Tries to fill the input buffer and make buffer_.size() >= n
  // If after executing Fill(n), buffer_.size() < n, we have reached EOF.
  void Fill(size_t n);
};

}  // namespace parser
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_CORE_PARSER_INPUT_BUFFER_H_
