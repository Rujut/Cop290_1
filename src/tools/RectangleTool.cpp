#include "RectangleTool.h"

void RectangleTool::onPress(const QPoint &pos,
                            std::vector<std::shared_ptr<GraphicsObject>> &) {
    currentRectangle_ = std::make_shared<Rectangle>(pos);
}

void RectangleTool::onMove(const QPoint &pos) {
    if (currentRectangle_) {
        currentRectangle_->setEndPoint(pos);
    }
}

void RectangleTool::onRelease(const QPoint &,
                              std::vector<std::shared_ptr<GraphicsObject>> &objects) {
    if (currentRectangle_) {
        objects.push_back(currentRectangle_);
        currentRectangle_ = nullptr;
    }
}

void RectangleTool::drawPreview(QPainter &painter) const {
    if (currentRectangle_) {
        currentRectangle_->draw(painter);
    }
}
