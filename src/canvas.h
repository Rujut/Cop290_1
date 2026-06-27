#include <QWidget>
#include<memory>
#include<vector>
#include "model/Freehand.h"
#include "model/GraphicsObject.h"
#include "tools/Tool.h"
#include <stack>
using namespace std;
class Rectangle;

class Canvas : public QWidget {
    Q_OBJECT
    public: 
        explicit Canvas(QWidget *parent = nullptr);
        void setTool(std::unique_ptr<Tool> tool);
        const vector<shared_ptr<GraphicsObject>>& getObjects() const;
        void setObjects(const vector<shared_ptr<GraphicsObject>> &objects);
        std::shared_ptr<GraphicsObject> getSelectedObject() const;
        void saveState();
        void undo();
        void redo();
        void copy();
        void paste();
        void cut();
    protected:
        void paintEvent(QPaintEvent *event) override;
        void mousePressEvent(QMouseEvent *event) override;
        void mouseMoveEvent(QMouseEvent *event) override;
        void mouseReleaseEvent(QMouseEvent *event) override;
    private:
        bool drawing_;
        bool moving_ = false;
        bool resizing_ = false;
        QPoint lastMousePos_;
        vector<shared_ptr<GraphicsObject>> objects_;
        std::unique_ptr<Tool> currentTool_;
        std::shared_ptr<GraphicsObject> selectedObject_;
        std::shared_ptr<GraphicsObject> clipboard_;
        std::vector<std::vector<std::shared_ptr<GraphicsObject>>> undoHistory_;
        int historyIndex_ = -1;
        void pushHistory();
        std::vector<std::shared_ptr<GraphicsObject>> makeSnapshot() const;
};
