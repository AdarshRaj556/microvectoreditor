#include "model/objects/text.h"

#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <sstream>
#include <string>

#include "core/serialization/xml_escape.h"
#include "model/bounding_box.h"
namespace microvectoreditor {
namespace model {

Text::Text(double x, double y, const std::string& content, double font_size)
    : x_(x), y_(y), text_(content), font_size_(font_size) {}

void Text::Move(double dx, double dy) {
  x_ += dx;
  y_ += dy;
}

void Text::Resize(const BoundingBox& box) {
  // Scale the font-size by scale factor and try to translate the new bounding
  // box to previous position
  BoundingBox old_box{GetBoundingBox()};
  if (old_box.GetWidth() == 0 || old_box.GetHeight() == 0) return;

  double scale_factor_x = box.GetWidth() / old_box.GetWidth();
  double scale_factor_y = box.GetHeight() / old_box.GetHeight();
  double scale_factor = std::min(scale_factor_x, scale_factor_y);

  // Clamp the font to prevent it from getting too small
  font_size_ *= scale_factor;
  if (font_size_ < 6.0) font_size_ = 6.0;

  BoundingBox new_box{GetBoundingBox()};
  double dx{0.0};
  double dy{0.0};

  // 0.5 works well as a tolerance practically
  if (std::abs(box.min_x - old_box.min_x) < 0.5)
    dx = old_box.min_x - new_box.min_x;
  if (std::abs(box.min_y - old_box.min_y) < 0.5)
    dy = old_box.min_y - new_box.min_y;
  if (std::abs(box.max_x - old_box.max_x) < 0.5)
    dx = old_box.max_x - new_box.max_x;
  if (std::abs(box.max_y - old_box.max_y) < 0.5)
    dy = old_box.max_y - new_box.max_y;
  Move(dx, dy);
}

BoundingBox Text::GetBoundingBox() const {
  // Since Qt is the renderer, sadly there is no other way to get bounding box
  QFont font;
  font.setPointSizeF(font_size_);
  QFontMetricsF metrics(font);
  QRectF bounding_rectangle{
      metrics.boundingRect(QString::fromStdString(text_))};

  double min_x{x_ + bounding_rectangle.left()};
  double max_x{x_ + bounding_rectangle.right()};
  double min_y{y_ + bounding_rectangle.top()};
  double max_y{y_ + bounding_rectangle.bottom()};
  return BoundingBox{min_x, min_y, max_x, max_y};
}

bool Text::ContainsPoint(double x, double y) const {
  return GetBoundingBox().ContainsPoint(x, y);
}

void Text::Render(QPainter& painter) const {
  ApplyStyle(painter);

  QFont font;
  font.setPointSizeF(font_size_);
  painter.setFont(font);

  QPainterPath path;  // text drawn as path to preserve stroke and fill
  path.addText(x_, y_, font, QString::fromStdString(text_));
  painter.drawPath(path);
}

std::string Text::ToSvgRepresentation() const {  // text uses x, y and font size
  std::stringstream ss;
  ss << "<text";
  ss << " fill=" << '"' << GetFillColour() << '"';
  ss << " stroke=" << '"' << GetStrokeColour() << '"';
  ss << " stroke-width=" << '"' << GetStrokeWidth() << '"';
  ss << " x=" << '"' << x_ << '"';
  ss << " y=" << '"' << y_ << '"';
  ss << " font-size=" << '"' << font_size_ << '"';
  ss << ">";
  ss << serialization::EncodeEntities(text_);
  ss << "</text>";

  return ss.str();
}
}  // namespace model
}  // namespace microvectoreditor
