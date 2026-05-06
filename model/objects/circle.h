#ifndef MICROVECTOREDITOR_MODEL_OBJECTS_CIRCLE_H_
#define MICROVECTOREDITOR_MODEL_OBJECTS_CIRCLE_H_

#include <string>

#include "model/bounding_box.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

class Circle : public Clonable<Circle> {
 public:
  // Constructs a circle from center coordinates and radius
  Circle(double cx, double cy, double radius);

  // From GraphicsObject
  void Move(double dx, double dy) override;
  void Resize(const BoundingBox& box) override;
  BoundingBox GetBoundingBox() const override;
  bool ContainsPoint(double x, double y) const override;
  void Render(QPainter& painter) const override;
  std::string ToSvgRepresentation() const override;

 private:
  double cx_;
  double cy_;
  double radius_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_OBJECTS_CIRCLE_H_
