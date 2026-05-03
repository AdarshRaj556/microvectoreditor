#ifndef MICROVECTOREDITOR_MODEL_OBJECTS_GRAPHICS_OBJECT_H_
#define MICROVECTOREDITOR_MODEL_OBJECTS_GRAPHICS_OBJECT_H_

#include <memory>
#include <string>

#include "model/bounding_box.h"

class QPainter;

namespace microvectoreditor {
namespace model {

class GraphicsObject {
 public:
  virtual ~GraphicsObject() = default;

  // Translates the object from its current position by (dx, dy)
  virtual void Move(double dx, double dy) = 0;

  // Resizes the object to fit the BoundingBox box
  virtual void Resize(const BoundingBox& box) = 0;

  // Gets the bounding (enclosing) box for the current shape
  virtual BoundingBox GetBoundingBox() const = 0;

  // Checks whether the object contains the point (x, y)
  virtual bool ContainsPoint(double x, double y) const = 0;

  // Renders the object to the screen using painter
  virtual void Render(QPainter& painter) const = 0;

  // Converts the object to its SVG+XML representation
  virtual std::string ToSvgRepresentation() const = 0;

  // Makes a copy of the object. Used in cut/copy/paste
  virtual std::unique_ptr<GraphicsObject> Clone() const = 0;

  // Change style of the object
  void SetFillColour(const std::string& colour);
  void SetStrokeColour(const std::string& colour);
  void SetStrokeWidth(double stroke_width);

  // Get the current style of the object
  std::string GetFillColour() const;
  std::string GetStrokeColour() const;
  double GetStrokeWidth() const;

 protected:
  // Used to apply stroke/fill style for derived objects
  void ApplyStyle(QPainter& painter) const;

 private:
  std::string fill_colour_{"none"};
  std::string stroke_colour_{"black"};
  double stroke_width_{1.0};
};

// A CRTP helper to avoid implementing a Clone function for each derived class
// Template code must be in the header and is acceptable as per Google's style
// guide
template <typename Derived>
class Clonable : public GraphicsObject {
 public:
  std::unique_ptr<GraphicsObject> Clone() const override {
    return std::make_unique<Derived>(static_cast<const Derived&>(*this));
  }
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_OBJECTS_GRAPHICS_OBJECT_H_
