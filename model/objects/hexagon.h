#ifndef MICROVECTOREDITOR_MODEL_OBJECTS_HEXAGON_H_
#define MICROVECTOREDITOR_MODEL_OBJECTS_HEXAGON_H_

#include <string>
#include <vector>

#include "model/objects/graphics_object.h"
#include "model/point.h"

namespace microvectoreditor {
namespace model {

class Hexagon : public Clonable<Hexagon> {
 public:
  // Constructs hexagon using center and vertex coordinates (used in GUI)
  Hexagon(double cx, double cy, double px, double py);

  // Constructs hexagon using 6 vertices (used in Parser)
  explicit Hexagon(const std::vector<Point>& vertices);

  // From GraphicsObject
  void Move(double dx, double dy) override;
  void Resize(const BoundingBox& box) override;
  BoundingBox GetBoundingBox() const override;
  bool ContainsPoint(double x, double y) const override;
  void Render(QPainter& painter) const override;
  std::string ToSvgRepresentation() const override;

 private:
  std::vector<Point> vertices_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_OBJECTS_HEXAGON_H_
