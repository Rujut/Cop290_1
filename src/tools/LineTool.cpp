#include "LineTool.h"

void LineTool::onPress(const QPoint &pos,
                       std::vector<std::shared_ptr<GraphicsObject>> &) {
    currentLine_ = std::make_shared<Line>(pos);
}

void LineTool::onMove(const QPoint &pos) {
    if (currentLine_) {
        currentLine_->setEndPoint(pos);
    }
}

void LineTool::onRelease(const QPoint &,
                         std::vector<std::shared_ptr<GraphicsObject>> &objects) {
    if (currentLine_) {
        objects.push_back(currentLine_);
        currentLine_ = nullptr;
    }
}

void LineTool::drawPreview(QPainter &painter) const {
    if (currentLine_) {
        currentLine_->draw(painter);
    }
}
