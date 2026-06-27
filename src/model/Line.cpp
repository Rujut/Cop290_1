#include "Line.h"
#include<sstream>
#include<cmath>
#include<QLineF>

Line::Line(const QPoint &start): start_(start), end_(start) {}

void Line::setEndPoint(const QPoint &end){
    end_ = end;
}

void Line::draw(QPainter &painter) const{

    QPen pen(strokeColor_);
    pen.setWidth(3);
    painter.setPen(pen);

    painter.drawLine(start_, end_);
}

std::string Line::toSvg() const{
    std::stringstream ss;
    ss << "<line x1=\"" << start_.x() 
       << "\" y1=\"" << start_.y() 
       << "\" x2=\"" << end_.x() 
       << "\" y2=\"" << end_.y() 
       << "\" stroke=\""
       << strokeColor_.name().toStdString()
       << "\" stroke-width=\"3\" fill=\"none\" />\n";
    return ss.str();
}

bool Line::contains(const QPoint &point) const{
    QLineF line(start_, end_);
    if(line.length() == 0.0) {
        return false;
    }
    double distance = QLineF(point, start_).length() + QLineF(point, end_).length() - line.length();
    return std::abs(distance) < 5.0;
}

QRect Line::boundingRect() const{
    return QRect(start_, end_).normalized();
}
void Line::moveBy(int dx, int dy){
    start_.rx() += dx;
    start_.ry() += dy;
    end_.rx() += dx;
    end_.ry() += dy;
}

void Line::resize(const QPoint& newPos){
    end_ = newPos;
}

std::shared_ptr<GraphicsObject> Line::clone() const{
    return std::make_shared<Line>(*this);
}