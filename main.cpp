#include "mainwindow.h"
#include "ui_maindown.h"
#include <QApplication>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    connect(ui->checkBox,   &QCheckBox::toggled, this, &MainWindow::onCheckBoxToggled);
    connect(ui->checkBox_2, &QCheckBox::toggled, this, &MainWindow::onCheckBoxToggled);
    connect(ui->checkBox_3, &QCheckBox::toggled, this, &MainWindow::onCheckBoxToggled);

    // Делаем прогресс-бар подвижным сам по себе с помощью таймера
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]() {
        int val = ui->progressBar->value() + 1;
        if (val > 100) {
            val = 0;
        }
        ui->progressBar->setValue(val);
    });
    timer->start(50); // Обновление каждые 50 мс
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onCheckBoxToggled(bool checked)
{
    if (sender() == ui->checkBox) {
        ui->pushButton->setVisible(checked);
    } else if (sender() == ui->checkBox_2) {
        ui->lineEdit->setVisible(checked);
    } else if (sender() == ui->checkBox_3) {
        ui->progressBar->setVisible(checked);
    }
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
