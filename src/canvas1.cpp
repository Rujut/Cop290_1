#include "canvas.h"
#include <QMouseEvent>
void Canvas::mousePressEvent(QMouseEvent* event){
    if (event->button() == Qt::RightButton) {
        selectedObject_ = nullptr;
        for (auto it = objects_.rbegin(); it != objects_.rend(); ++it) {
            if ((*it)->contains(event->pos())) {
                selectedObject_ = *it;
                break;
            }
        }
        update();
        return;
    }
    if (event->button() == Qt::LeftButton) {
        if (selectedObject_){
            QRect bounds     = selectedObject_->boundingRect();
            QRect outerZone  = bounds.adjusted(-6, -6,  6,  6);
            QRect innerZone  = bounds.adjusted( 6,  6, -6, -6);
            bool  isFreehand = (dynamic_cast<Freehand*>(selectedObject_.get()) != nullptr);
            if (!isFreehand && outerZone.contains(event->pos()) &&
                !innerZone.contains(event->pos())){
                resizing_     = true;
                moving_       = false;
                lastMousePos_ = event->pos();
                return;
            }
            if (selectedObject_->contains(event->pos())) {
                moving_       = true;
                resizing_     = false;
                lastMousePos_ = event->pos();
                return;
            }
        }
        moving_   = false;
        resizing_ = false;
        currentTool_->onPress(event->pos(), objects_);
        update();
    }
}
void Canvas::mouseMoveEvent(QMouseEvent* event){
    if (resizing_ && selectedObject_) {
        selectedObject_->resize(event->pos());
        update();
        return;
    }
    if (moving_ && selectedObject_) {
        int dx = event->pos().x() - lastMousePos_.x();
        int dy = event->pos().y() - lastMousePos_.y();
        selectedObject_->moveBy(dx, dy);
        lastMousePos_ = event->pos();
        update();
        return;
    }
    currentTool_->onMove(event->pos());
    update();
}
void Canvas::mouseReleaseEvent(QMouseEvent* event){
    if (event->button() == Qt::RightButton) return;
    if (moving_ || resizing_) {
        moving_   = false;
        resizing_ = false;
        pushHistory();
        update();
        return;
    }
    currentTool_->onRelease(event->pos(), objects_);
    pushHistory();
    update();
}