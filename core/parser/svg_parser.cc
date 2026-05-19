#include "core/parser/svg_parser.h"

#include <cmath>
#include <memory>
#include <utility>

#include "core/parser/token_defs.h"

namespace microvectoreditor {
namespace parser {

SvgParser::SvgParser(Scanner& scanner)
    : scanner_(scanner), current_token_(scanner.NextToken()) {}

std::unique_ptr<model::Diagram> SvgParser::Parse() {
  current_diagram_ = std::make_unique<model::Diagram>();

  ParseDocument();  // ignore whether the parsing succeeded and return the
                    // diagram which could be successfully parsed
  return std::move(current_diagram_);
}

bool SvgParser::Match(TokenType token_type) {
  if (current_token_.type != token_type) return false;
  Consume();
  return true;
}

void SvgParser::Consume() { current_token_ = scanner_.NextToken(); }

}  // namespace parser
}  // namespace microvectoreditor
