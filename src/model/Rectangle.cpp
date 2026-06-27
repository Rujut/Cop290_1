#include "Rectangle.h"
#include<algorithm>
#include<sstream>
using namespace std;
Rectangle :: Rectangle(const  QPoint &start): start_(start), end_(start){}

void Rectangle::setEndPoint(const QPoint &end){
    end_ = end;
}

void recdimensions(const QPoint &start_, const QPoint &end_, int &x, int &y, int &w, int &h){
    x=std::min(start_.x(),end_.x());
    y=std::min(start_.y(),end_.y());
    w=std::abs(end_.x()-start_.x());
    h=std::abs(end_.y()-start_.y());
}

void Rectangle::draw(QPainter &painter) const{

    QPen pen(strokeColor_);
    pen.setWidth(3);
    painter.setPen(pen);
    QBrush brush(fillColor_);
    painter.setBrush(brush);

    int x,y,w,h;
    recdimensions(start_,end_,x,y,w,h);
    painter.drawRect(x,y,w,h);
}
string Rectangle::toSvg() const{
    int x,y,w,h;
    recdimensions(start_,end_,x,y,w,h);
    stringstream ss;
    ss<<"<rect x=\""<<x
      <<"\" y=\""<<y
      <<"\" width=\""<<w
      <<"\" height=\""<<h
      << "\" stroke=\""
      << strokeColor_.name().toStdString()
      << "\" fill=\""
      << (fillColor_ == Qt::transparent
           ? "none"
           : fillColor_.name().toStdString())
      << "\" stroke-width=\"3\" />\n";
    return ss.str();
}

bool Rectangle::contains(const QPoint &point) const{
    int x,y,w,h;
    recdimensions(start_,end_,x,y,w,h);
    QRect rect(x, y, w, h);
    return rect.contains(point);
}

QRect Rectangle::boundingRect() const{
    int x,y,w,h;
    recdimensions(start_,end_,x,y,w,h);
    return QRect(x, y, w, h);
}

void Rectangle::moveBy(int dx, int dy){
    start_.rx() += dx;
    start_.ry() += dy;
    end_.rx() += dx;
    end_.ry() += dy;
}

void Rectangle::resize(const QPoint& newPos){
    end_ = newPos;
}

std::shared_ptr<GraphicsObject> Rectangle::clone() const{
    return std::make_shared<Rectangle>(*this);
}