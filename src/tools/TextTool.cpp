#include "TextTool.h"
#include <QInputDialog>

void TextTool::onPress(const QPoint &pos,
                       std::vector<std::shared_ptr<GraphicsObject>> &objects) {

    bool ok;
    QString text = QInputDialog::getText(
        nullptr,
        "Insert Text",
        "Enter text:",
        QLineEdit::Normal,
        "",
        &ok);

    if (ok && !text.isEmpty()) {
        auto textObj = std::make_shared<TextObject>(
            pos,
            text.toStdString());

        objects.push_back(textObj);
    }
}
