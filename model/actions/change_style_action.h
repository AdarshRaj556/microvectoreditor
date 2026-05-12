#ifndef MICROVECTOREDITOR_MODEL_ACTIONS_CHANGE_STYLE_ACTION_H_
#define MICROVECTOREDITOR_MODEL_ACTIONS_CHANGE_STYLE_ACTION_H_

#include <cstddef>

#include "model/actions/action.h"
#include "model/diagram.h"

namespace microvectoreditor {
namespace model {

class ChangeStyleAction : public Action {
 public:
  // Stores the action as before and after styles
  ChangeStyleAction(Diagram& diagram, size_t object_index, const Style& before,
                    const Style& after);

  // From Action
  void Execute() override;
  void Unexecute() override;

 private:
  Diagram& diagram_;
  size_t object_index_;
  Style before_;
  Style after_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_ACTIONS_CHANGE_STYLE_ACTION_H_
