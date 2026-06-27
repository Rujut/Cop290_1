#include "TextObject.h"
#include<sstream>

TextObject::TextObject(const QPoint &position, const std:: string &text)
    : position_(position), text_(text) {}

void TextObject::draw(QPainter &painter) const {
    QFont font;
    font.setPointSize(fontSize_);
    painter.setFont(font);
    QPen pen(strokeColor_);
    painter.setPen(pen);
    painter.drawText(position_, QString::fromStdString(text_));
}

std::string TextObject::toSvg() const {
    std::stringstream ss;
    ss << "<text x=\"" << position_.x() 
       << "\" y=\"" << position_.y()
       << "\" font-size=\""<<fontSize_
       <<"\" fill=\""<< strokeColor_.name().toStdString()
       << "\">"
       << text_
       << "</text>\n";
    return ss.str();
}

bool TextObject::contains(const QPoint &point) const {
    QFont font;
    font.setPointSize(fontSize_);
    QFontMetrics fm(font);
    QRect rect = fm.boundingRect(QString::fromStdString(text_));
    rect.moveTo(position_.x(),position_.y()-fm.ascent());
    return rect.contains(point);
}

QRect TextObject::boundingRect() const {
    QFont font;
    font.setPointSize(fontSize_);
    QFontMetrics fm(font);
    QRect rect = fm.boundingRect(QString::fromStdString(text_));
    rect.moveTo(position_.x(),position_.y()-fm.ascent());
    return rect;
}

void TextObject::moveBy(int dx, int dy) {
    position_.rx() += dx;
    position_.ry() += dy;
}


void TextObject::setFontSize(int size) {
    fontSize_ = std::max(8, size);
}

int TextObject::fontSize() const {
    return fontSize_;
}

void TextObject::resize(const QPoint& newPos) {
    int delta = newPos.y() - position_.y();
    int newSize = fontSize_ + delta/10;
    fontSize_ = std::max(8, newSize);
}

std::shared_ptr<GraphicsObject> TextObject::clone() const{
    return std::make_shared<TextObject>(*this);
}