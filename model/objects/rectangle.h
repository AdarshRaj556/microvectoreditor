#ifndef MICROVECTOREDITOR_MODEL_OBJECTS_RECTANGLE_H_
#define MICROVECTOREDITOR_MODEL_OBJECTS_RECTANGLE_H_

#include <string>

#include "model/bounding_box.h"
#include "model/objects/graphics_object.h"

namespace microvectoreditor {
namespace model {

// Changing corner radii is NOT supported after creation as mentioned on Piazza

class Rectangle : public Clonable<Rectangle> {
 public:
  // Constructs a Rectangle from the coordinates of top left corner and
  // optionally corner radii if the rectangle is rounded
  Rectangle(double x, double y, double width, double height, double rx = 0.0,
            double ry = 0.0);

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
  double width_;
  double height_;

  double rx_;
  double ry_;
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_OBJECTS_RECTANGLE_H_
