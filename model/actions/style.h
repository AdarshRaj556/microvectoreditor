#ifndef MICROVECTOREDITOR_MODEL_ACTIONS_STYLE_H_
#define MICROVECTOREDITOR_MODEL_ACTIONS_STYLE_H_

#include <string>

namespace microvectoreditor {
namespace model {

// Style is a combination of fill colour, stroke colour and stroke width
struct Style {
  std::string fill_colour;
  std::string stroke_colour;
  double stroke_width;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_ACTIONS_STYLE_H_
