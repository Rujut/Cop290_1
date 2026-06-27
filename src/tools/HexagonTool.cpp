#include "HexagonTool.h"

void HexagonTool::onPress(const QPoint &pos,
                          std::vector<std::shared_ptr<GraphicsObject>> &) {
    currentHex_ = std::make_shared<Hexagon>(pos);
}

void HexagonTool::onMove(const QPoint &pos) {
    if (currentHex_) {
        currentHex_->setEdgePoint(pos);
    }
}

void HexagonTool::onRelease(const QPoint &,
                            std::vector<std::shared_ptr<GraphicsObject>> &objects) {
    if (currentHex_) {
        objects.push_back(currentHex_);
        currentHex_ = nullptr;
    }
}

void HexagonTool::drawPreview(QPainter &painter) const {
    if (currentHex_) {
        currentHex_->draw(painter);
    }
}