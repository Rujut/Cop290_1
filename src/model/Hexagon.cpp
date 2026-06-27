#include "Hexagon.h"
#include<cmath>
#include<sstream>

Hexagon::Hexagon(const QPoint &center) : center_(center), edge_(center) {}

void Hexagon::setEdgePoint(const QPoint &edge) {
    edge_ = edge;
}

void hexdimensions(const QPoint &center_, const QPoint &edge_, int &dx, int &dy, int &radius){
    dx = edge_.x() - center_.x();
    dy = edge_.y() - center_.y();
    radius = static_cast<int>(std::sqrt(dx*dx+dy*dy)); 
}

void Hexagon::draw(QPainter &painter) const {

    QPen pen(strokeColor_);
    pen.setWidth(3);
    painter.setPen(pen);
    QBrush brush(fillColor_);
    painter.setBrush(brush);

    int dx,dy,radius;
    hexdimensions(center_,edge_,dx,dy,radius);
    QPolygon polygon;
    for(int i=0; i<6; ++i) {
        double angle = i*M_PI/3.0;
        int x = center_.x() + static_cast<int>(radius * std::cos(angle));
        int y = center_.y() + static_cast<int>(radius * std::sin(angle));
        polygon.append(QPoint(x, y));
    }
    painter.drawPolygon(polygon);
}

std::string Hexagon::toSvg() const {
    int dx,dy,radius;
    hexdimensions(center_,edge_,dx,dy,radius);
    std::stringstream ss;
    ss << "<polygon points=\"";
    for(int i=0; i<6; ++i) {
        double angle = i*M_PI/3.0;
        int x = center_.x()+static_cast<int>(radius * std::cos(angle));
        int y = center_.y()+static_cast<int>(radius * std::sin(angle));
        ss << x << "," << y << " ";
    }
    ss << "\" stroke=\""
       << strokeColor_.name().toStdString()
       << "\" fill=\""
       << (fillColor_ == Qt::transparent ? "none" : fillColor_.name().toStdString())
       << "\" stroke-width=\"3\" />\n";
    return ss.str();
}

bool Hexagon::contains(const QPoint &point) const {
    int dx,dy,radius;
    hexdimensions(center_,edge_,dx,dy,radius);
    QPolygon polygon;
    for(int i=0; i<6; ++i) {
        double angle = i*M_PI/3.0;
        int x = center_.x()+static_cast<int>(radius*std::cos(angle));
        int y = center_.y()+static_cast<int>(radius*std::sin(angle));
        polygon.append(QPoint(x, y));
    }
    return polygon.containsPoint(point,Qt::WindingFill);
}
QRect Hexagon::boundingRect() const {
    int dx,dy,radius;
    hexdimensions(center_,edge_,dx,dy,radius);
    return QRect(center_.x()-radius,center_.y()-radius,2*radius,2*radius);
}

void Hexagon::moveBy(int dx, int dy) {
    center_ += QPoint(dx, dy);
    edge_ += QPoint(dx, dy);
}

void Hexagon::resize(const QPoint& newPos) {
    edge_ = newPos;
}

std::shared_ptr<GraphicsObject> Hexagon::clone() const {
    return std::make_shared<Hexagon>(*this);
}