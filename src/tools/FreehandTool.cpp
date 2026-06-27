#include "FreehandTool.h"

void FreehandTool::onPress(const QPoint &pos,
                           std::vector<std::shared_ptr<GraphicsObject>> &objects) {
    currentStroke_ = std::make_shared<Freehand>();
    currentStroke_->addPoint(pos);
    objects.push_back(currentStroke_);
}

void FreehandTool::onMove(const QPoint &pos) {
    if (currentStroke_) {
        currentStroke_->addPoint(pos);
    }
}

void FreehandTool::onRelease(const QPoint &,
                             std::vector<std::shared_ptr<GraphicsObject>> &) {
    currentStroke_ = nullptr;
}