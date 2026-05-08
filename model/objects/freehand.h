#ifndef MICROVECTOREDITOR_MODEL_OBJECTS_FREEHAND_H_
#define MICROVECTOREDITOR_MODEL_OBJECTS_FREEHAND_H_

#include <string>
#include <vector>

#include "model/objects/graphics_object.h"
#include "model/point.h"

namespace microvectoreditor {
namespace model {

class Freehand : public Clonable<Freehand> {
 public:
  Freehand() = default;
  explicit Freehand(const std::vector<Point>& points);

  // Adds a point to the freehand object. Used for freehand tool in GUI
  void AddPoint(double x, double y);

  // From GraphicsObject
  void Move(double dx, double dy) override;
  void Resize(const BoundingBox& box) override;
  BoundingBox GetBoundingBox() const override;
  bool ContainsPoint(double x, double y) const override;
  void Render(QPainter& painter) const override;
  std::string ToSvgRepresentation() const override;

 private:
  std::vector<Point> points_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_OBJECTS_FREEHAND_H_
