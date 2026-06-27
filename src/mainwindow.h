#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<memory>
class Canvas;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    Canvas *canvas_;
    void createMenus();
    void createToolBar();
};

#endif
