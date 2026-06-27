#ifndef ROUNDEDRECTANGLE_H
#define ROUNDEDRECTANGLE_H
#include "GraphicsObject.h"
#include<QPoint>
#include<string>

class RoundedRectangle : public GraphicsObject {
    public:
        RoundedRectangle(const QPoint &start);
        void setEndPoint(const QPoint &end);
        void draw(QPainter &painter) const override;
        std::string toSvg() const override;
        bool contains(const QPoint &point) const override ;
        QRect boundingRect() const override;
        void moveBy(int dx, int dy) override;
        void resize(const QPoint& newPos) override;
        void setRadius(int r);
        std::shared_ptr<GraphicsObject> clone() const override;
    private:
        QPoint start_;
        QPoint end_;
        int radius_ = 20;
};

#endif