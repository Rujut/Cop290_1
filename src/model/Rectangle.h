#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "GraphicsObject.h"
#include <QPoint>
#include<QRect>

class Rectangle : public GraphicsObject{
    public:
        Rectangle(const QPoint &start);
        void setEndPoint(const QPoint &end);
        void draw(QPainter &painter) const override;
        std::string toSvg() const override;
        bool contains(const QPoint &point) const override ;
        QRect boundingRect() const override;
        void moveBy(int dx, int dy) override;
        void resize(const QPoint& newPos) override;
        std::shared_ptr<GraphicsObject> clone() const override;
    private:
        QPoint start_;
        QPoint end_;
};

#endif