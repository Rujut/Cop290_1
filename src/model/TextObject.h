#ifndef TEXTOBJECT_H
#define TEXTOBJECT_H
#include "GraphicsObject.h"
#include<QPoint>
#include<string>

class TextObject : public GraphicsObject {
    public:
        TextObject(const QPoint &position, const std::string &text);
        void draw(QPainter &painter) const override;
        std::string toSvg() const override;
        bool contains(const QPoint &point) const override ;
        QRect boundingRect() const override;
        void moveBy(int dx, int dy) override;
        void setFontSize(int size);
        int fontSize() const;
        void resize(const QPoint& newPos) override;
        std::shared_ptr<GraphicsObject> clone() const override;
    private:
        QPoint position_;
        std::string text_;
        int fontSize_ = 16;
};

#endif
