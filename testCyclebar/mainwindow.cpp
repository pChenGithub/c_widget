#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->widget->setSize(400);
    ui->widget->setLineWidth(20);
    ui->widget->setRotateRange(225, 270, ROTATE_ANTICLOCKWISE);
    ui->widget->setValue(29);
    //
    ui->widget->addColor(0, Qt::red);
    ui->widget->addColor(0.5, Qt::green);
    ui->widget->addColor(1, Qt::red);
    //
    ui->widget->setRange(-10, 60);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_horizontalSlider_valueChanged(int value)
{
    ui->widget->setValue(value);
}
