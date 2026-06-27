#ifndef TEXTTOOL_H
#define TEXTTOOL_H

#include "Tool.h"
#include "../model/TextObject.h"

class TextTool : public Tool {
public:
    void onPress(const QPoint &pos,
                 std::vector<std::shared_ptr<GraphicsObject>> &objects) override;

    void onMove(const QPoint &) override {}
    void onRelease(const QPoint &,
                   std::vector<std::shared_ptr<GraphicsObject>> &) override {}

private:
};

#endif