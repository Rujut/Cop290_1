#ifndef GRAPHICSOBJECT_H
#define GRAPHICSOBJECT_H

#include <QPainter>
#include<string>
#include<QColor>
#include<QRect>

class GraphicsObject{
    public:
        virtual ~GraphicsObject() = default;
        virtual void draw(QPainter &painter) const = 0;
        virtual std::string toSvg() const = 0;
        virtual bool contains(const QPoint &point) const = 0;
        virtual QRect boundingRect() const = 0;
        virtual void moveBy(int dx,int dy) = 0;
        virtual void resize(const QPoint& newPos) = 0; 
        virtual std::shared_ptr<GraphicsObject> clone() const = 0;
        void setStrokeColor(const QColor &color){
            strokeColor_ = color;
        }

        void setFillColor(const QColor &color){
            fillColor_ = color;
        }

        QColor strokeColor() const{
            return strokeColor_;
        }

        QColor fillColor() const{
            return fillColor_;
        }
    protected:
        QColor strokeColor_ = Qt::black;
        QColor fillColor_ = Qt::transparent;
};

#endif