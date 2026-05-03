#include "model/bounding_box.h"

namespace microvectoreditor {
namespace model {

double BoundingBox::GetWidth() const { return max_x - min_x; }

double BoundingBox::GetHeight() const { return max_y - min_y; }

bool BoundingBox::ContainsPoint(double x, double y) const {
  // Box contains (x, y) iff min_x <= x <= max_x and min_y <= y <= max_y
  return min_x <= x && x <= max_x && min_y <= y && y <= max_y;
}

bool BoundingBox::operator==(const BoundingBox& other) {
  // All atttributes must be equal for two bounding boxes to be equal
  return min_x == other.min_x && min_y == other.min_y && max_x == other.max_x &&
         max_y == other.max_y;
}

}  // namespace model
}  // namespace microvectoreditor
