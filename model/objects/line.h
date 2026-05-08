#ifndef MICROVECTOREDITOR_MODEL_OBJECTS_LINE_H_
#define MICROVECTOREDITOR_MODEL_OBJECTS_LINE_H_

#include <string>

#include "model/bounding_box.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

class Line : public Clonable<Line> {
 public:
  // Construct line using two points
  Line(double x1, double y1, double x2, double y2);

  // From GraphicsObject
  void Move(double dx, double dy) override;
  void Resize(const BoundingBox& box) override;
  BoundingBox GetBoundingBox() const override;
  bool ContainsPoint(double x, double y) const override;
  void Render(QPainter& painter) const override;
  std::string ToSvgRepresentation() const override;

 private:
  double x1_;
  double y1_;
  double x2_;
  double y2_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_OBJECTS_LINE_H_
