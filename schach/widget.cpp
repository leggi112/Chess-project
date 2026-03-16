#include "widget.hpp"
#include "ui_widget.h"
#include <QMessageBox>

Widget::Widget(QWidget *parent) : QWidget(parent), ui(new Ui::Widget) {
  ui->setupUi(this);
}

Widget::~Widget() { delete ui; }

void Widget::on_pushButton_clicked()
{
    //placeholder
    QMessageBox msgBox;
    msgBox.setText("Client plays");
    msgBox.exec();
}


void Widget::on_pushButton_2_clicked()
{
    //placeholder
    QMessageBox msgBox;
    msgBox.setText("Server plays");
    msgBox.exec();
}


void Widget::on_pushButton_3_clicked()
{
    //placeholder
    QMessageBox msgBox;
    msgBox.setText("Random player selection");
    msgBox.exec();
}

