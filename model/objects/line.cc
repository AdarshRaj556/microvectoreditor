#include "model/objects/line.h"

#include <QLineF>
#include <QPainter>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <string>

namespace microvectoreditor {
namespace model {

Line::Line(double x1, double y1, double x2, double y2)
    : x1_(x1), y1_(y1), x2_(x2), y2_(y2) {}

void Line::Move(double dx, double dy) {
  x1_ += dx;
  x2_ += dx;
  y1_ += dy;
  y2_ += dy;
}

void Line::Resize(const BoundingBox& box) {
  // Scales the current box (this can be done for each point individually) and
  // translate the box so obtained to the required min_x, min_y
  // Standard vector graphics resize, cannot scale when width/height is 0
  BoundingBox current_box{GetBoundingBox()};
  if (current_box.GetWidth() == 0 || current_box.GetHeight() == 0) return;

  double scale_factor_x{box.GetWidth() / current_box.GetWidth()};
  double scale_factor_y{box.GetHeight() / current_box.GetHeight()};

  x1_ = box.min_x + (x1_ - current_box.min_x) * scale_factor_x;
  y1_ = box.min_y + (y1_ - current_box.min_y) * scale_factor_y;
  x2_ = box.min_x + (x2_ - current_box.min_x) * scale_factor_x;
  y2_ = box.min_y + (y2_ - current_box.min_y) * scale_factor_y;
}

BoundingBox Line::GetBoundingBox() const {
  double min_x{std::min(x1_, x2_)};
  double max_x{std::max(x1_, x2_)};
  double min_y{std::min(y1_, y2_)};
  double max_y{std::max(y1_, y2_)};

  return BoundingBox{min_x, min_y, max_x, max_y};
}

bool Line::ContainsPoint(double x, double y) const {
  // This is NOT done using BoundingBox since if a line is perfectly vertical or
  // perfectly horizontal it would be almost impossible to select it
  // Selection is intead done if the closest point is at <= 12 distance
  // Line is (y-y1)(x2-x1)-(x-x1)(y2-y1) = 0. This gives the distance formula
  double delta_x{x2_ - x1_};
  double delta_y{y2_ - y1_};

  double length_of_line_squared{delta_x * delta_x + delta_y * delta_y};
  if (length_of_line_squared == 0.0) {
    // line is a point. (should not happen)
    double dist_x{x - x1_};
    double dist_y{y - y1_};
    double distance_to_line{std::sqrt(dist_x * dist_x + dist_y * dist_y)};
    return distance_to_line <= 12.0;
  }
  double numerator = std::abs((y - y1_) * delta_x - (x - x1_) * delta_y);
  double distance_to_line{numerator / std::sqrt(length_of_line_squared)};
  if (distance_to_line > 12.0) return false;

  // Check if the closest point is actually on the line
  double projection{((x - x1_) * delta_x + (y - y1_) * delta_y) /
                    length_of_line_squared};
  return 0 <= projection && projection <= 1;
}

void Line::Render(QPainter& painter) const {
  // Render using QLineF
  ApplyStyle(painter);

  QLineF line = QLineF(x1_, y1_, x2_, y2_);
  painter.drawLine(line);
}

std::string Line::ToSvgRepresentation() const {
  // line has x1, x2, y1, y2
  std::stringstream ss;

  ss << "<line";
  ss << " stroke=" << '"' << GetStrokeColour() << '"';
  ss << " stroke-width=" << '"' << GetStrokeWidth() << '"';
  ss << " x1=" << '"' << x1_ << '"';
  ss << " y1=" << '"' << y1_ << '"';
  ss << " x2=" << '"' << x2_ << '"';
  ss << " y2=" << '"' << y2_ << '"';
  ss << " />";

  return ss.str();
}
}  // namespace model
}  // namespace microvectoreditor
