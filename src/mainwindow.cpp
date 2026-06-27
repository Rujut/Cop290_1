#include "mainwindow.h"
#include "canvas.h"
#include<QMenuBar>
#include<QAction>
#include<QMenu>
#include "svg/SvgWriter.h"
#include "svg/SvgParser.h"
#include<QFileDialog>
#include<QColorDialog>
#include<QKeySequence>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
        setWindowTitle("Painter App - COP290");
        resize(900, 650);
        canvas_ = new Canvas(this);
        setCentralWidget(canvas_);
        createMenus();
        createToolBar();
}
void MainWindow::createMenus(){
    QMenu *fileMenu = menuBar()->addMenu("File");
    QMenu *editMenu = menuBar()->addMenu("Edit");
    QAction *newAction = new QAction("New", this);
    QAction *saveAction = new QAction("Save", this);
    QAction *openAction = new QAction("Open", this);
    fileMenu->addAction(newAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(openAction);
    QAction *undoAction = new QAction("Undo", this);
    QAction *redoAction = new QAction("Redo", this);
    QAction *copyAction = new QAction("Copy", this);
    QAction *cutAction = new QAction("Cut", this);
    QAction *pasteAction = new QAction("Paste", this);
    QAction *strokeColorAction = new QAction("Stroke Color", this);
    QAction *fillColorAction = new QAction("Fill Color", this);
    undoAction->setShortcut(QKeySequence::Undo);
    redoAction->setShortcut(QKeySequence::Redo);
    copyAction->setShortcut(QKeySequence::Copy);
    cutAction->setShortcut(QKeySequence::Cut);
    pasteAction->setShortcut(QKeySequence::Paste);
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);
    editMenu->addSeparator();
    editMenu->addAction(copyAction);
    editMenu->addAction(cutAction);
    editMenu->addAction(pasteAction);
    editMenu->addSeparator();
    editMenu->addAction(strokeColorAction);
    editMenu->addAction(fillColorAction);
    connect(newAction, &QAction::triggered, this, [this](){
        MainWindow *newWindow = new MainWindow();
        newWindow->setAttribute(Qt::WA_DeleteOnClose);
        newWindow->show();
    });
    connect(saveAction, &QAction::triggered, this, [this](){
        QString filename = QFileDialog::getSaveFileName(this, "Save SVG", "", "SVG Files (*.svg)");
        if(!filename.isEmpty()){
            if(!filename.endsWith(".svg")){
                filename += ".svg";
            }
            SvgWriter::write(filename.toStdString(), canvas_->getObjects());
        }
    });
    connect(openAction, &QAction::triggered, this, [this](){
        QString filename = QFileDialog::getOpenFileName(this, "Open SVG", "", "SVG Files (*.svg)");
        if(!filename.isEmpty()){
            auto objects = SvgParser::parse(filename.toStdString());
            canvas_->setObjects(objects);
        }
    });
    connect(undoAction, &QAction::triggered, this, [this]() {canvas_->undo();});
    connect(redoAction, &QAction::triggered, this, [this]() {canvas_->redo();});
    connect(copyAction, &QAction::triggered, this, [this]() {canvas_->copy();});
    connect(cutAction, &QAction::triggered, this, [this]() {canvas_->cut();});
    connect(pasteAction, &QAction::triggered, this, [this]() {canvas_->paste();});
    connect(strokeColorAction, &QAction::triggered, this, [this](){
        auto selected = canvas_->getSelectedObject();
        if(!selected) return;
        QColor color = QColorDialog::getColor(Qt::black, this, "Select Stroke Color");
        if(!color.isValid()){ return; }
        selected->setStrokeColor(color);
        canvas_->update();
        canvas_->saveState();
    });
    connect(fillColorAction, &QAction::triggered, this, [this](){
        auto selected = canvas_->getSelectedObject();
        if(!selected) return;
        QColor color = QColorDialog::getColor(Qt::transparent, this, "Select Fill Color");
        if(!color.isValid()){ return; }
        canvas_->getSelectedObject()->setFillColor(color);
        canvas_->update();
        canvas_->saveState();
    });
}
