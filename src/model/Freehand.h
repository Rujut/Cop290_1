#ifndef FREEHAND_H
#define FREEHAND_H

#include "GraphicsObject.h"
#include<QPoint>
#include<QVector>

class Freehand : public GraphicsObject{
    public:
        Freehand();
        void addPoint(const QPoint &point);
        void draw(QPainter &painter) const override;
        std::string toSvg() const override;
        bool contains(const QPoint &point) const override ;
        QRect boundingRect() const override;
        void moveBy(int dx, int dy) override;
        void resize(const QPoint& newPos) override;
        std::shared_ptr<GraphicsObject> clone() const override;
    private:
        QVector<QPoint> points_;
};

#endif