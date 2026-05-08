#include "model/objects/hexagon.h"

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
Hexagon::Hexagon(double cx, double cy, double px, double py) {
  double radius{std::sqrt((px - cx) * (px - cx) + (py - cy) * (py - cy))};
  double base_angle{std::atan2(py - cy, px - cx)};

  const double kPi{4.0 * std::atan(1.0)};  // pi is 4tan^(-1)(1)
  for (int i{0}; i < 6; ++i) {
    double angle{base_angle + i * kPi / 3.0};  // angle in a hexagon is 60deg
    double x{cx + radius * std::cos(angle)};
    double y{cy + radius * std::sin(angle)};
    vertices_.push_back(Point{x, y});
  }
}

Hexagon::Hexagon(const std::vector<Point>& vertices) : vertices_(vertices) {}
void Hexagon::Move(double dx, double dy) {  // just translate all points
  for (Point& p : vertices_) {
    p.x += dx;
    p.y += dy;
  }
}

void Hexagon::Resize(const BoundingBox& box) {  // Same as freehand.
  BoundingBox current_box{GetBoundingBox()};
  if (current_box.GetWidth() == 0 || current_box.GetHeight() == 0) return;

  double scale_factor_x{box.GetWidth() / current_box.GetWidth()};
  double scale_factor_y{box.GetHeight() / current_box.GetHeight()};
  for (Point& p : vertices_) {
    p.x = box.min_x + (p.x - current_box.min_x) * scale_factor_x;
    p.y = box.min_y + (p.y - current_box.min_y) * scale_factor_y;
  }
}

BoundingBox Hexagon::GetBoundingBox() const {
  if (vertices_.empty()) return {0, 0, 0, 0};  // should not happen

  double min_x{vertices_[0].x};
  double max_x{vertices_[0].x};
  double min_y{vertices_[0].y};
  double max_y{vertices_[0].y};
  for (const Point& p : vertices_) {
    min_x = std::min(min_x, p.x);
    max_x = std::max(max_x, p.x);
    min_y = std::min(min_y, p.y);
    max_y = std::max(max_y, p.y);
  }
  return BoundingBox{min_x, min_y, max_x, max_y};
}

bool Hexagon::ContainsPoint(double x, double y) const {
  return GetBoundingBox().ContainsPoint(x, y);  // BoundingBox selection
}

void Hexagon::Render(QPainter& painter) const {
  ApplyStyle(painter);
  QVector<QPointF> vertices;  // Need to convert to Qt's representation
  for (const Point& p : vertices_) {
    vertices.append(QPointF(p.x, p.y));
  }

  QPolygonF hexagon{QPolygonF(vertices)};
  painter.drawPolygon(hexagon);
}

std::string Hexagon::ToSvgRepresentation() const {
  std::stringstream ss;
  // hexagon is represented as polygon, points same as freehand
  ss << "<polygon";
  ss << " fill=" << '"' << GetFillColour() << '"';
  ss << " stroke=" << '"' << GetStrokeColour() << '"';
  ss << " stroke-width=" << '"' << GetStrokeWidth() << '"';
  ss << " points=" << '"';
  size_t i{0};
  for (const Point& p : vertices_) {
    ss << p.x << "," << p.y;
    if (i != vertices_.size() - 1) ss << " ";
    ++i;
  }
  ss << '"';
  ss << " />";

  return ss.str();
}
}  // namespace model
}  // namespace microvectoreditor
