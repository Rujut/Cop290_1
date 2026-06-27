#ifndef TOOL_H
#define TOOL_H

#include <QPoint>
#include <vector>
#include <memory>
#include<QPainter>

class GraphicsObject;

class Tool {
public:
    virtual ~Tool() = default;

    virtual void onPress(const QPoint &pos,
                         std::vector<std::shared_ptr<GraphicsObject>> &objects) = 0;

    virtual void onMove(const QPoint &pos) = 0;

    virtual void onRelease(const QPoint &pos,
                           std::vector<std::shared_ptr<GraphicsObject>> &objects) = 0;

    virtual void drawPreview(QPainter &painter) const {}
};

#endif