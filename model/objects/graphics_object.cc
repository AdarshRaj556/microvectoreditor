#include "model/objects/graphics_object.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <string>

namespace microvectoreditor {
namespace model {

std::string GraphicsObject::GetFillColour() const { return fill_colour_; }

std::string GraphicsObject::GetStrokeColour() const { return stroke_colour_; }

double GraphicsObject::GetStrokeWidth() const { return stroke_width_; }

void GraphicsObject::SetFillColour(const std::string& colour) {
  fill_colour_ = colour;
}

void GraphicsObject::SetStrokeColour(const std::string& colour) {
  stroke_colour_ = colour;
}

void GraphicsObject::SetStrokeWidth(double stroke_width) {
  stroke_width_ = stroke_width;
}

void GraphicsObject::ApplyStyle(QPainter& painter) const {
  // No fill is done when fill colour is none
  if (fill_colour_ == "none") {
    painter.setBrush(Qt::NoBrush);
  } else {
    QColor colour{QColor(QString::fromStdString(fill_colour_))};
    painter.setBrush(QBrush(colour));
  }

  // No stroke is done when stroke colour is none or stroke width is zero
  if (stroke_colour_ == "none" || stroke_width_ == 0.0) {
    painter.setPen(Qt::NoPen);
  } else {
    QColor colour{QColor(QString::fromStdString(stroke_colour_))};
    painter.setPen(QPen(colour, stroke_width_));
  }
}

}  // namespace model
}  // namespace microvectoreditor
