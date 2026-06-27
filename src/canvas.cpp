#include "canvas.h"
#include <QPainter>
#include "model/Rectangle.h"
#include "tools/FreehandTool.h"
#include "tools/RectangleTool.h"
Canvas::Canvas(QWidget *parent): QWidget(parent){
    setMinimumSize(600, 400);
    setAutoFillBackground(true);
    currentTool_ = std::make_unique<FreehandTool>();
    pushHistory();
}
void Canvas::setTool(std::unique_ptr<Tool> tool) {currentTool_ = std::move(tool);}
const vector<shared_ptr<GraphicsObject>>& Canvas::getObjects() const {return objects_;}
std::shared_ptr<GraphicsObject> Canvas::getSelectedObject() const {return selectedObject_;}
void Canvas::setObjects(const vector<shared_ptr<GraphicsObject>>& objects){
    objects_ = objects;
    selectedObject_ = nullptr;
    historyIndex_ = -1;
    undoHistory_.clear();
    pushHistory();
    update();
}
std::vector<std::shared_ptr<GraphicsObject>> Canvas::makeSnapshot() const{
    std::vector<std::shared_ptr<GraphicsObject>> snap;
    snap.reserve(objects_.size());
    for (const auto& obj : objects_)
        snap.push_back(obj->clone());
    return snap;
}
void Canvas::pushHistory(){   
    if (historyIndex_ + 1<static_cast<int>(undoHistory_.size()))
        undoHistory_.erase(undoHistory_.begin() + historyIndex_ + 1,
                           undoHistory_.end());

    undoHistory_.push_back(makeSnapshot());
    historyIndex_ = static_cast<int>(undoHistory_.size())-1;
}
void Canvas::saveState() { pushHistory();}
void Canvas::undo(){
    if (historyIndex_ <= 0) return;
    --historyIndex_;
    objects_.clear();
    for (const auto& obj : undoHistory_[historyIndex_])
        objects_.push_back(obj->clone());
    selectedObject_ = nullptr;
    update();
}
void Canvas::redo(){
    if (historyIndex_ >= static_cast<int>(undoHistory_.size()) - 1) return;
    ++historyIndex_;
    objects_.clear();
    for (const auto& obj : undoHistory_[historyIndex_])
        objects_.push_back(obj->clone());
    selectedObject_ = nullptr;
    update();
}

void Canvas::copy(){
    if (selectedObject_) clipboard_ = selectedObject_->clone();
}
void Canvas::paste(){
    if (!clipboard_) return;
    auto pasted = clipboard_->clone();
    pasted->moveBy(10, 10);
    objects_.push_back(pasted);
    pushHistory();
    update();
}
void Canvas::cut(){
    if (!selectedObject_) return;
    clipboard_ = selectedObject_->clone();
    objects_.erase(std::remove(objects_.begin(), objects_.end(), selectedObject_),objects_.end());
    selectedObject_ = nullptr;
    pushHistory();
    update();
}
void Canvas::paintEvent(QPaintEvent*){
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(Qt::black);
    pen.setWidth(3);
    painter.setPen(pen);
    for (const auto& obj : objects_) {
        obj->draw(painter);
        if (obj == selectedObject_) {
            QPen highlightPen(Qt::magenta);
            highlightPen.setWidth(2);
            highlightPen.setStyle(Qt::DashLine);
            painter.setPen(highlightPen);
            painter.setBrush(Qt::NoBrush);
            painter.drawRect(obj->boundingRect());
            painter.setPen(pen);
        }
    }
    currentTool_->drawPreview(painter);
}
