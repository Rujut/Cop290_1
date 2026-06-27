#ifndef LINETOOL_H
#define LINETOOL_H

#include "Tool.h"
#include "../model/Line.h"

class LineTool : public Tool {
public:
    void onPress(const QPoint &pos,
                 std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void onMove(const QPoint &pos) override;

    void onRelease(const QPoint &pos,
                   std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void drawPreview(QPainter &painter) const override;

private:
    std::shared_ptr<Line> currentLine_;
};

#endif