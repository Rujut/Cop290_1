#include "RoundedRectangleTool.h"

void RoundedRectangleTool::onPress(const QPoint &pos,
                                   std::vector<std::shared_ptr<GraphicsObject>> &) {
    currentRect_ = std::make_shared<RoundedRectangle>(pos);
}

void RoundedRectangleTool::onMove(const QPoint &pos) {
    if (currentRect_) {
        currentRect_->setEndPoint(pos);
    }
}

void RoundedRectangleTool::onRelease(const QPoint &,
                                     std::vector<std::shared_ptr<GraphicsObject>> &objects) {
    if (currentRect_) {
        objects.push_back(currentRect_);
        currentRect_ = nullptr;
    }
}

void RoundedRectangleTool::drawPreview(QPainter &painter) const {
    if (currentRect_) {
        currentRect_->draw(painter);
    }
}