#ifndef CIRCLETOOL_H
#define CIRCLETOOL_H

#include "Tool.h"
#include "../model/Circle.h"

class CircleTool : public Tool {
public:
    void onPress(const QPoint &pos,
                 std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void onMove(const QPoint &pos) override;

    void onRelease(const QPoint &pos,
                   std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void drawPreview(QPainter &painter) const override;

private:
    std::shared_ptr<Circle> currentCircle_;
};

#endif