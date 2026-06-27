#include "Circle.h"
#include<cmath>
#include<sstream>

Circle::Circle(const QPoint &center): center_(center), edge_(center) {}

void Circle::setEdgePoint(const QPoint &edge){
    edge_ = edge;
}

void dimensions(const QPoint &center_, const QPoint &edge_, int &dx, int &dy, int &radius){
    dx = edge_.x() - center_.x();
    dy = edge_.y() - center_.y();
    radius = static_cast<int>(std::sqrt(dx*dx+dy*dy)); 
}

void Circle::draw(QPainter &painter) const{

    QPen pen(strokeColor_);
    pen.setWidth(3);
    painter.setPen(pen);
    QBrush brush(fillColor_);
    painter.setBrush(brush);

    int dx,dy,radius;
    dimensions(center_,edge_,dx,dy,radius);
    painter.drawEllipse(center_, radius, radius);
}

std::string Circle::toSvg() const{
    int dx,dy,radius;
    dimensions(center_,edge_,dx,dy,radius);
    std::stringstream ss;
    ss << "<circle cx=\"" << center_.x()
       << "\" cy=\"" << center_.y() 
       << "\" r=\"" << radius 
       << "\" stroke=\""<<strokeColor_.name().toStdString()<<"\" " 
       <<"fill=\""
       <<(fillColor_ == Qt::transparent ? "none" : fillColor_.name().toStdString())
       <<"\" "
       <<" stroke-width=\"3\" />\n";
    return ss.str();
}

bool Circle::contains(const QPoint &point) const{
    int dx = point.x() - center_.x();
    int dy = point.y() - center_.y();
    int radius = static_cast<int>(std::sqrt((edge_.x() - center_.x())*(edge_.x() - center_.x()) + (edge_.y() - center_.y())*(edge_.y() - center_.y())));
    return ((dx*dx + dy*dy) <= (radius * radius));
}

QRect Circle::boundingRect() const{
    int dx,dy,radius;
    dimensions(center_,edge_,dx,dy,radius);
    return QRect(center_ - QPoint(radius, radius), QSize(2*radius,2*radius));
}

void Circle:: moveBy(int dx, int dy){
    center_ += QPoint(dx, dy);
    edge_ += QPoint(dx, dy);
}

void Circle::resize(const QPoint& newPos){
    edge_ = newPos;
}

std::shared_ptr<GraphicsObject> Circle::clone() const{
    return std::make_shared<Circle>(*this);
}