#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    QTextEdit* textEditLeft = ui ->textEditLeft;
    QTextEdit* textEditRight = ui ->textEditRight;
    QPushButton* button = ui -> pushButton;

    button ->setText(
        (button ->text() == "->") ? "<-" : "->"
    );

    QString temp = textEditLeft -> toPlainText();
    textEditLeft->setPlainText(textEditRight->toPlainText());
    textEditRight->setPlainText(temp);
}

