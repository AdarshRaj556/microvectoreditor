#ifndef MICROVECTOREDITOR_MODEL_OBJECTS_TEXT_H_
#define MICROVECTOREDITOR_MODEL_OBJECTS_TEXT_H_

#include <string>

#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

class Text : public Clonable<Text> {
 public:
  // Construct a text object using coordinates of the start of the baseline and
  // the text content. Default font size chosen as 30 for visibility reasons
  Text(double x, double y, const std::string& content, double font_size = 30.0);

  // From GraphicsObject
  void Move(double dx, double dy) override;
  void Resize(const BoundingBox& box) override;
  BoundingBox GetBoundingBox() const override;
  bool ContainsPoint(double x, double y) const override;
  void Render(QPainter& painter) const override;
  std::string ToSvgRepresentation() const override;

 private:
  double x_;
  double y_;
  std::string text_;
  double font_size_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_OBJECTS_TEXT_H_
