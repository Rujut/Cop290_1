#ifndef RECTANGLETOOL_H
#define RECTANGLETOOL_H

#include "Tool.h"
#include "../model/Rectangle.h"

class RectangleTool : public Tool {
public:
    void onPress(const QPoint &pos,
                 std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void onMove(const QPoint &pos) override;

    void onRelease(const QPoint &pos,
                   std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void drawPreview(QPainter &painter) const override;

private:
    std::shared_ptr<Rectangle> currentRectangle_;
};

#endif
