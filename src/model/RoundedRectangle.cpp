#include "RoundedRectangle.h"
#include<sstream>
#include<QPainterPath>
#include<algorithm>
#include<cmath>

RoundedRectangle::RoundedRectangle(const QPoint &start): start_(start), end_(start) {}

void RoundedRectangle::setEndPoint(const QPoint &end){
    end_ = end;
}

void dimensions(const QPoint &start_, const QPoint &end_, int &x, int &y, int &w, int &h){
    x=std::min(start_.x(),end_.x());
    y=std::min(start_.y(),end_.y());
    w=std::abs(end_.x()-start_.x());
    h=std::abs(end_.y()-start_.y());
}

void RoundedRectangle::draw(QPainter &painter) const{

    QPen pen(strokeColor_);
    pen.setWidth(3);
    painter.setPen(pen);
    QBrush brush(fillColor_);
    painter.setBrush(brush);
    int x,y,w,h;
    dimensions(start_,end_,x,y,w,h);
    painter.drawRoundedRect(x, y, w, h, radius_, radius_);
}

std::string RoundedRectangle::toSvg() const{
    int x,y,w,h;
    dimensions(start_,end_,x,y,w,h);
    std::stringstream ss;
    ss << "<rect x=\"" << x 
       << "\" y=\"" << y 
       << "\" width=\"" << w 
       << "\" height=\"" << h 
       << "\" rx=\"" << radius_ 
       << "\" ry=\"" << radius_ 
       << "\" stroke=\""
       << strokeColor_.name().toStdString()
       << "\" fill=\""
       << (fillColor_ == Qt::transparent ? "none" : fillColor_.name().toStdString())
       << "\" stroke-width=\"3\" />\n";
    return ss.str();
}

bool RoundedRectangle::contains(const QPoint &point) const{
    int x,y,w,h;
    dimensions(start_,end_,x,y,w,h);

    QRectF rect(x, y, w, h);
    QPainterPath path;
    path.addRoundedRect(rect, radius_, radius_);
    return path.contains(point);
}

QRect RoundedRectangle::boundingRect() const{
    int x,y,w,h;
    dimensions(start_,end_,x,y,w,h);
    return QRect(x, y, w, h);
}

void RoundedRectangle::moveBy(int dx, int dy){
    start_.rx() += dx;
    start_.ry() += dy;
    end_.rx() += dx;
    end_.ry() += dy;
}

void RoundedRectangle::resize(const QPoint& newPos){
    end_ = newPos;
}

std::shared_ptr<GraphicsObject> RoundedRectangle::clone() const{
    return std::make_shared<RoundedRectangle>(*this);
}

void RoundedRectangle::setRadius(int r){
    radius_ = r;
}