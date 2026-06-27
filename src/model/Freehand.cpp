#include "Freehand.h"
#include<sstream>
#include<cmath>
using namespace std;

Freehand::Freehand() {}

void Freehand :: addPoint(const QPoint &point){
    points_.append(point);
}

void Freehand::draw(QPainter &painter) const{

    QPen pen(strokeColor_);
    pen.setWidth(3);
    painter.setPen(pen);
    QBrush brush(fillColor_);
    painter.setBrush(brush);

    for(int i=1;i<points_.size();i++){
        painter.drawLine(points_[i-1],points_[i]);
    }
}

string Freehand::toSvg() const{
    if(points_.empty()) return "";
    stringstream ss;
    ss << "<polyline points=\"";
    for(const auto &point : points_){
        ss << point.x() << "," << point.y() << " ";
    }
    ss << "\" stroke=\""
       << strokeColor_.name().toStdString()
       <<"\" fill=\"none\" stroke-width=\"3\" />\n"; 
    return ss.str();
}

bool Freehand::contains(const QPoint &point) const{
    for(size_t i=1;i<points_.size();i++){
        QLineF segment(points_[i-1], points_[i]);
        if(segment.length()==0.0) {
            continue;
        }
        double distance = QLineF(point, points_[i-1]).length() + QLineF(point, points_[i]).length() - segment.length();
        if(std::abs(distance) < 5.0) {
            return true;
        }
    }
    return false;
}

QRect Freehand::boundingRect() const{
    if(points_.empty()) return QRect();
    int minX, minY,maxX, maxY;
    minX = maxX = points_[0].x();
    minY = maxY = points_[0].y();
    for(const auto &point : points_){
        minX = min(minX, point.x());
        minY = min(minY, point.y());
        maxX = max(maxX, point.x());
        maxY = max(maxY, point.y());
    }
    return QRect(minX, minY, maxX - minX, maxY - minY);
}

void Freehand::moveBy(int dx, int dy){
    for(auto &point : points_){
        point.rx() += dx;
        point.ry() += dy;
    }
}

void Freehand::resize(const QPoint& newPos){
    // for this resizing doesn't make sense.
}

std::shared_ptr<GraphicsObject> Freehand::clone() const{
    return std::make_shared<Freehand>(*this);
}