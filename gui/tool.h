#ifndef MICROVECTOREDITOR_GUI_TOOL_H_
#define MICROVECTOREDITOR_GUI_TOOL_H_

namespace microvectoreditor {
namespace gui {

// Supported tool types
enum class Tool {
  kSelect,

  kRectangle,
  kRoundedRectangle,
  kCircle,
  kLine,
  kHexagon,
  kFreehand,
  kText
};

}  // namespace gui
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_GUI_TOOL_H_
