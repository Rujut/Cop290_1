#ifndef HEXAGONTOOL_H
#define HEXAGONTOOL_H

#include "Tool.h"
#include "../model/Hexagon.h"

class HexagonTool : public Tool {
public:
    void onPress(const QPoint &pos,
                 std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void onMove(const QPoint &pos) override;

    void onRelease(const QPoint &pos,
                   std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void drawPreview(QPainter &painter) const override;

private:
    std::shared_ptr<Hexagon> currentHex_;
};

#endif