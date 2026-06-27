#include "CircleTool.h"

void CircleTool::onPress(const QPoint &pos,
                         std::vector<std::shared_ptr<GraphicsObject>> &) {
    currentCircle_ = std::make_shared<Circle>(pos);
}

void CircleTool::onMove(const QPoint &pos) {
    if (currentCircle_) {
        currentCircle_->setEdgePoint(pos);
    }
}

void CircleTool::onRelease(const QPoint &,
                           std::vector<std::shared_ptr<GraphicsObject>> &objects) {
    if (currentCircle_) {
        objects.push_back(currentCircle_);
        currentCircle_ = nullptr;
    }
}

void CircleTool::drawPreview(QPainter &painter) const {
    if (currentCircle_) {
        currentCircle_->draw(painter);
    }
}