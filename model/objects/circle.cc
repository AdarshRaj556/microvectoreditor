#include "model/objects/circle.h"

#include <QPainter>
#include <algorithm>
#include <sstream>
#include <string>

#include "model/bounding_box.h"

namespace microvectoreditor {
namespace model {

Circle::Circle(double cx, double cy, double radius)
    : cx_(cx), cy_(cy), radius_(radius) {}

void Circle::Move(double dx, double dy) {
  cx_ += dx;
  cy_ += dy;
}

void Circle::Resize(const BoundingBox& box) {
  double box_width{box.GetWidth()};
  double box_height{box.GetHeight()};

  BoundingBox old_box{GetBoundingBox()};

  // Try to resize maintaining aspect ratio by checking which corner of the old
  // box matches the new box's corner
  radius_ = std::min(box_width, box_height) / 2.0;
  if (box.min_x == old_box.min_x && box.min_y == old_box.min_y) {
    cx_ = box.min_x + radius_;
    cy_ = box.min_y + radius_;
    return;
  }

  if (box.min_x == old_box.min_x && box.max_y == old_box.max_y) {
    cx_ = box.min_x + radius_;
    cy_ = box.max_y - radius_;
    return;
  }

  if (box.max_x == old_box.max_x && box.max_y == old_box.max_y) {
    cx_ = box.max_x - radius_;
    cy_ = box.max_y - radius_;
    return;
  }

  if (box.max_x == old_box.max_x && box.min_y == old_box.min_y) {
    cx_ = box.max_x - radius_;
    cy_ = box.min_y + radius_;
    return;
  }

  // If trying to resize uniformly fails, fit circle into the box
  cx_ = (box.min_x + box.max_x) / 2.0;
  cy_ = (box.min_y + box.max_y) / 2.0;
}

BoundingBox Circle::GetBoundingBox() const {
  double min_x{cx_ - radius_};
  double max_x{cx_ + radius_};
  double min_y{cy_ - radius_};
  double max_y{cy_ + radius_};

  return BoundingBox{min_x, min_y, max_x, max_y};
}

bool Circle::ContainsPoint(double x, double y) const {
  // distance between (x, y) and center <= r
  double delta_x{x - cx_};
  double delta_y{y - cy_};

  return delta_x * delta_x + delta_y * delta_y <= radius_ * radius_;
}

void Circle::Render(QPainter& painter) const {
  ApplyStyle(painter);
  painter.drawEllipse(QPointF(cx_, cy_), radius_, radius_);
}

std::string Circle::ToSvgRepresentation() const {
  // circle uses cx, cy and r
  std::stringstream ss;

  ss << "<circle";
  ss << " fill=" << '"' << GetFillColour() << '"';
  ss << " stroke=" << '"' << GetStrokeColour() << '"';
  ss << " stroke-width=" << '"' << GetStrokeWidth() << '"';
  ss << " cx=" << '"' << cx_ << '"';
  ss << " cy=" << '"' << cy_ << '"';
  ss << " r=" << '"' << radius_ << '"';
  ss << " />";

  return ss.str();
}

}  // namespace model
}  // namespace microvectoreditor
