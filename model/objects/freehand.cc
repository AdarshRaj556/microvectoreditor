#include "model/objects/freehand.h"

#include <QPainter>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <string>
#include <vector>

#include "model/bounding_box.h"
#include "model/point.h"

namespace microvectoreditor {
namespace model {

Freehand::Freehand(const std::vector<Point>& points) : points_(points) {}
void Freehand::AddPoint(double x, double y) { points_.push_back(Point{x, y}); }

void Freehand::Move(double dx, double dy) {
  // All points translate by (dx, dy)
  for (Point& p : points_) {
    p.x += dx;
    p.y += dy;
  }
}

void Freehand::Resize(const BoundingBox& box) {
  // Scales the current box (this can be done for each point individually) and
  // translate the box so obtained to the required min_x, min_y
  // Standard vector graphics resize, cannot scale when width/height is 0
  BoundingBox current_box{GetBoundingBox()};
  if (current_box.GetWidth() == 0 || current_box.GetHeight() == 0) return;
  double scale_factor_x{box.GetWidth() / current_box.GetWidth()};
  double scale_factor_y{box.GetHeight() / current_box.GetHeight()};
  for (Point& p : points_) {
    p.x = box.min_x + (p.x - current_box.min_x) * scale_factor_x;
    p.y = box.min_y + (p.y - current_box.min_y) * scale_factor_y;
  }
}

BoundingBox Freehand::GetBoundingBox() const {
  if (points_.empty()) return {0, 0, 0, 0};  // Should not happen
  double min_x{points_[0].x};
  double max_x{points_[0].x};
  double min_y{points_[0].y};
  double max_y{points_[0].y};

  for (const Point& p : points_) {
    min_x = std::min(min_x, p.x);
    max_x = std::max(max_x, p.x);
    min_y = std::min(min_y, p.y);
    max_y = std::max(max_y, p.y);
  }
  return BoundingBox{min_x, min_y, max_x, max_y};
}

bool Freehand::ContainsPoint(double x, double y) const {
  // BoundingBox selection for Freehand
  return GetBoundingBox().ContainsPoint(x, y);
}

void Freehand::Render(QPainter& painter) const {
  if (points_.size() < 2) return;  // No point in rendering single point

  ApplyStyle(painter);
  painter.setBrush(Qt::NoBrush);  // Fill is IGNORED for Freehand

  QVector<QPointF> points;
  for (const Point& p : points_) {
    points.append(QPointF(p.x, p.y));
  }

  QPolygonF bounding_polygon{QPolygonF(points)};
  painter.drawPolyline(bounding_polygon);
}

std::string Freehand::ToSvgRepresentation() const {
  // Freehand stored as polyline. Fill is IGNORED
  std::stringstream ss;
  ss << "<polyline";
  ss << " fill=" << '"' << "none" << '"';
  ss << " stroke=" << '"' << GetStrokeColour() << '"';
  ss << " stroke-width=" << '"' << GetStrokeWidth() << '"';
  ss << " points=" << '"';

  // Points stored in a series of x,y's separated by space
  size_t i{0};
  for (const Point& p : points_) {
    ss << p.x << "," << p.y;
    if (i != points_.size() - 1) ss << " ";
    ++i;
  }
  ss << '"';
  ss << " />";
  return ss.str();
}

}  // namespace model
}  // namespace microvectoreditor
