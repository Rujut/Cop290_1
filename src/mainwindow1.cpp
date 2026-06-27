#include "mainwindow.h"
#include<QToolBar>
#include "canvas.h"
#include "tools/FreehandTool.h"
#include "tools/RectangleTool.h"
#include "tools/CircleTool.h"
#include "tools/LineTool.h"
#include "tools/RoundedRectangleTool.h"
#include "tools/HexagonTool.h"
#include "tools/TextTool.h"
void MainWindow::createToolBar(){
    //creating leftside fixed vertical bar
    QToolBar *toolBar = new QToolBar("Tools", this);
    toolBar->setOrientation(Qt::Vertical);
    toolBar->setMovable(false);
    toolBar->setFloatable(false);
    toolBar->setToolButtonStyle(Qt::ToolButtonTextOnly);

    //creating actions in this vertical bar
    QAction *freeHandAction = new QAction("Freehand", this);
    QAction *rectangleAction = new QAction("Rectangle", this);
    QAction *circleAction = new QAction("Circle", this);
    QAction *lineAction = new QAction("Line", this);
    QAction *roundedRectAction = new QAction("Rounded Rectangle", this);
    QAction *hexAction = new QAction("Hexagon", this);
    QAction *textAction = new QAction("Text", this);
    //adding buttons in this toolbar in this written order
    toolBar->addAction(freeHandAction);
    toolBar->addAction(rectangleAction);
    toolBar->addAction(circleAction);
    toolBar->addAction(lineAction);
    toolBar->addAction(roundedRectAction);
    toolBar->addAction(textAction);
    toolBar->addAction(hexAction);

    connect(freeHandAction, &QAction::triggered, this, [this](){
        canvas_->setTool(std::make_unique<FreehandTool>());
    });

    connect(rectangleAction, &QAction::triggered, this, [this](){
        canvas_->setTool(std::make_unique<RectangleTool>());
    });

    connect(circleAction, &QAction::triggered, this, [this](){
        canvas_->setTool(std::make_unique<CircleTool>());
    });

    connect(lineAction, &QAction::triggered, this, [this](){
        canvas_->setTool(std::make_unique<LineTool>());
    });

    connect(roundedRectAction, &QAction::triggered, this, [this](){
        canvas_->setTool(std::make_unique<RoundedRectangleTool>());
    });

    connect(hexAction, &QAction::triggered, this, [this](){
        canvas_->setTool(std::make_unique<HexagonTool>());
    });

    connect(textAction, &QAction::triggered, this, [this](){
        canvas_->setTool(std::make_unique<TextTool>());
    });
    //attach toolbar to the left of painter window
    addToolBar(Qt::LeftToolBarArea, toolBar);
}
