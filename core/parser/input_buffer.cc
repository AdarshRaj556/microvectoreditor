#include "core/parser/input_buffer.h"

#include <string>

namespace microvectoreditor {
namespace parser {

InputBuffer::InputBuffer(std::istream& input_stream) : input_(input_stream) {}

void InputBuffer::Fill(size_t n) {
  // Keep filling buffer until its size reaches n (or EOF is encountered)
  while (buffer_.size() < n) {
    char input_char;
    if (!input_.get(input_char)) return;
    buffer_.push_back(input_char);
  }
}

char InputBuffer::CurChar() {
  Fill(1);
  return buffer_.front();
}

void InputBuffer::Consume(size_t n) {
  for (size_t i{0}; i < n; ++i) {
    // The AtEof call ensures that the buffer is non-empty when pop_front is
    // called (otherwise we would have reached EOF)
    if (AtEof()) return;

    buffer_.pop_front();
  }
}

bool InputBuffer::LookingAt(const std::string& s) {
  Fill(s.size());  // To compare with s, we must have atleast s chars in buffer
  if (buffer_.size() < s.size()) return false;  // EOF was reached

  // Compare s.size() length prefix of buffer with s
  for (size_t i{0}; i < s.size(); ++i) {
    if (s[i] != buffer_[i]) return false;
  }

  return true;
}

bool InputBuffer::AtEof() {
  if (buffer_.size() > 0) return false;

  // Try to fill 1 character and return true if it could not be filled
  Fill(1);
  return buffer_.empty();
}

void InputBuffer::ConsumeWhitespace() {
  // Whitespace characters as per SVG spec are space, tab, carriage returns and
  // line feeds
  while (!AtEof()) {
    char c = CurChar();
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
      Consume();
    } else {
      break;
    }
  }
}

std::string InputBuffer::ConsumeUntil(const std::string& chars) {
  std::string consumed;
  while (!AtEof()) {
    char c{CurChar()};

    // c was found. Break and do not consume c.
    if (chars.find(c) != std::string::npos) break;
    consumed.push_back(c);
    Consume();
  }

  return consumed;
}

}  // namespace parser
}  // namespace microvectoreditor
