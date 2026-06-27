#ifndef FREEHANDTOOL_H
#define FREEHANDTOOL_H

#include "Tool.h"
#include "../model/Freehand.h"

class FreehandTool : public Tool {
public:
    void onPress(const QPoint &pos,
                 std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void onMove(const QPoint &pos) override;

    void onRelease(const QPoint &pos,
                   std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

private:
    std::shared_ptr<Freehand> currentStroke_;
};

#endif