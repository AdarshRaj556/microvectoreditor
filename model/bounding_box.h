#ifndef MICROVECTOREDITOR_MODEL_BOUNDING_BOX_H_
#define MICROVECTOREDITOR_MODEL_BOUNDING_BOX_H_

namespace microvectoreditor {
namespace model {

struct BoundingBox {
  double min_x;
  double min_y;
  double max_x;
  double max_y;

  // Returns the width of the box (max_x - min_x)
  double GetWidth() const;

  // Returns the height of the box (max_y - min_y)
  double GetHeight() const;

  // Check whether the box contains (x, y) in its interior
  bool ContainsPoint(double x, double y) const;

  // Helper to check if two bounding boxes are equal
  bool operator==(const BoundingBox& other);
};

}  // namespace model
}  // namespace microvectoreditor

#endif  // MICROVECTOREDITOR_MODEL_BOUNDING_BOX_H_
