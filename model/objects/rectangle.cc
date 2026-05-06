#include "model/objects/rectangle.h"

#include <QPainter>
#include <QRectF>
#include <sstream>
#include <string>

#include "model/bounding_box.h"

namespace microvectoreditor {
namespace model {

Rectangle::Rectangle(double x, double y, double width, double height, double rx,
                     double ry)
    : x_(x),
      y_(y),
      width_(width),
      height_(height),
      rx_(rx),
      ry_((ry == 0.0 ? rx : ry)) {}

void Rectangle::Move(double dx, double dy) {
  x_ += dx;
  y_ += dy;
}

void Rectangle::Resize(const BoundingBox& box) {
  BoundingBox current_box{GetBoundingBox()};

  x_ = box.min_x;
  y_ = box.min_y;
  width_ = box.max_x - box.min_x;
  height_ = box.max_y - box.min_y;

  // Scale radii
  if (current_box.GetWidth() != 0)
    rx_ *= box.GetWidth() / current_box.GetWidth();
  if (current_box.GetHeight() != 0)
    ry_ *= box.GetHeight() / current_box.GetHeight();
}

BoundingBox Rectangle::GetBoundingBox() const {
  double min_x{x_};
  double max_x{x_ + width_};
  double min_y{y_};
  double max_y{y_ + height_};

  return BoundingBox{min_x, min_y, max_x, max_y};
}

bool Rectangle::ContainsPoint(double x, double y) const {
  // Bounding box is the same as the shape for rectangle
  BoundingBox bounding_box{GetBoundingBox()};
  return bounding_box.ContainsPoint(x, y);
}

void Rectangle::Render(QPainter& painter) const {
  ApplyStyle(painter);
  QRectF rectangle(x_, y_, width_, height_);

  if (rx_ > 0.0 || ry_ > 0.0) {  // draw Rounded rectangle
    painter.drawRoundedRect(rectangle, rx_, ry_);
  } else {
    painter.drawRect(rectangle);
  }
}

std::string Rectangle::ToSvgRepresentation() const {
  // rectangle has x, y, width and height. Rounded variation has rx and ry also
  std::stringstream ss;
  ss << "<rect";
  ss << " fill=" << '"' << GetFillColour() << '"';
  ss << " stroke=" << '"' << GetStrokeColour() << '"';
  ss << " stroke-width=" << '"' << GetStrokeWidth() << '"';
  ss << " x=" << '"' << x_ << '"';
  ss << " y=" << '"' << y_ << '"';
  ss << " width=" << '"' << width_ << '"';
  ss << " height=" << '"' << height_ << '"';
  if (rx_ > 0.0) ss << " rx=" << '"' << rx_ << '"';
  if (ry_ > 0.0) ss << " ry=" << '"' << ry_ << '"';
  ss << " />";

  return ss.str();
}

}  // namespace model
}  // namespace microvectoreditor
