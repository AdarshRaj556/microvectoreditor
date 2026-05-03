#ifndef MICROVECTOREDITOR_MODEL_ACTIONS_ACTION_H_
#define MICROVECTOREDITOR_MODEL_ACTIONS_ACTION_H_

namespace microvectoreditor {
namespace model {

class Action {
 public:
  virtual ~Action() = default;

  // Executes the stored action
  virtual void Execute() = 0;

  // Executes the inverse of stored action
  virtual void Unexecute() = 0;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_ACTIONS_ACTION_H_
