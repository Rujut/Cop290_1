#ifndef CIRCLE_H
#define CIRCLE_H

#include "GraphicsObject.h"
#include<QPoint>
#include<string>

class Circle : public GraphicsObject {
    public:
        Circle(const QPoint &center);
        void setEdgePoint(const QPoint &edge);
        void draw(QPainter &painter) const override;
        std::string toSvg() const override;
        bool contains(const QPoint &point) const override ;
        QRect boundingRect() const override;
        void moveBy(int dx, int dy) override;
        void resize(const QPoint& newPos) override;
        std::shared_ptr<GraphicsObject> clone() const override;
    private:
        QPoint center_;
        QPoint edge_;
};

#endif