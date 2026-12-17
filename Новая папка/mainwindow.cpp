#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QFont>
#include <QTimer>
#include <cmath>
#include <QUrl>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    accumulator(0.0),
    currentInput("0"),
    waitingForOperand(true),
    errorState(false),
    isLadybugMode(true) {

    ui->setupUi(this);
    ladybugStyle = this->styleSheet();

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.8);

    QList<QPushButton*> digitButtons = {
        ui->btn0, ui->btn1, ui->btn2, ui->btn3, ui->btn4,
        ui->btn5, ui->btn6, ui->btn7, ui->btn8, ui->btn9
    };
    for (QPushButton *btn : digitButtons) {
        btn->setCursor(Qt::PointingHandCursor);
        connect(btn, &QPushButton::clicked, this, &MainWindow::digitClicked);
    }

    QList<QPushButton*> opButtons = {
        ui->btnAdd, ui->btnSub, ui->btnMul, ui->btnDiv
    };
    for (QPushButton *btn : opButtons) {
        btn->setCursor(Qt::PointingHandCursor);
        connect(btn, &QPushButton::clicked, this, &MainWindow::operatorClicked);
    }

    ui->btnPoint->setCursor(Qt::PointingHandCursor);
    ui->btnEqual->setCursor(Qt::PointingHandCursor);
    ui->btnClear->setCursor(Qt::PointingHandCursor);
    ui->btnSign->setCursor(Qt::PointingHandCursor);
    ui->btnTransform->setCursor(Qt::PointingHandCursor);

    connect(ui->btnPoint,     &QPushButton::clicked, this, &MainWindow::pointClicked);
    connect(ui->btnEqual,     &QPushButton::clicked, this, &MainWindow::equalClicked);
    connect(ui->btnClear,     &QPushButton::clicked, this, &MainWindow::clearClicked);
    connect(ui->btnSign,      &QPushButton::clicked, this, &MainWindow::changeSignClicked);
    connect(ui->btnTransform, &QPushButton::clicked, this, &MainWindow::transformClicked);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setDisplayFont(int pointSize) {
    QFont font = ui->display->font();
    font.setPointSize(pointSize);
    ui->display->setFont(font);
}

void MainWindow::updateDisplay() {
    setDisplayFont(30);
    ui->display->setText(currentInput);

    if (pendingOperator.isEmpty()) {
        if (waitingForOperand && currentInput == "0") {
            ui->expressionLabel->clear();
        }
    } else {
        QString leftStr = QString::number(accumulator, 'g', 12);
        if (waitingForOperand) {
            ui->expressionLabel->setText(leftStr + " " + pendingOperator);
        } else {
            ui->expressionLabel->setText(leftStr + " " + pendingOperator + " " + currentInput);
        }
    }
}

void MainWindow::transformClicked() {
    isLadybugMode = !isLadybugMode;

    player->stop();
    player->setPosition(0);

    if (isLadybugMode) {
        player->setSource(QUrl("qrc:/sounds/ladybug.mp3"));
        setDisplayFont(18);
        ui->display->setStyleSheet("background-color: transparent; border: none; color: #FFFFFF; padding-right: 4px;");
        ui->display->setText("Тикки, давай! 🐞");
    } else {
        player->setSource(QUrl("qrc:/sounds/catnoir.mp3"));
        setDisplayFont(18);
        ui->display->setStyleSheet("background-color: transparent; border: none; color: #F9FAFB; padding-right: 4px;");
        ui->display->setText("Плагг, когти! 🐾");
    }
    player->play();

    animateThemeWave(isLadybugMode);
}

void MainWindow::animateThemeWave(bool toLadybug) {
    QList<QList<QWidget*>> rows = {
        { ui->display },
        { ui->btnClear, ui->btnSign, ui->btnTransform, ui->btnDiv },
        { ui->btn7, ui->btn8, ui->btn9, ui->btnMul },
        { ui->btn4, ui->btn5, ui->btn6, ui->btnSub },
        { ui->btn1, ui->btn2, ui->btn3, ui->btnAdd },
        { ui->btn0, ui->btnPoint, ui->btnEqual }
    };

    // Стили кнопок Кота Нуара (без рамок)
    QString catDigit = "border-radius: 26px; font-size: 19px; font-weight: 600; border: none; background-color: #222428; color: #F9FAFB;";
    QString catOp    = "border-radius: 26px; font-size: 19px; font-weight: 600; border: none; background-color: #22C55E; color: #09090B;";
    QString catClear = "border-radius: 26px; font-size: 19px; font-weight: 600; border: none; background-color: #361C20; color: #F87171;";
    QString catEqual = "border-radius: 26px; font-size: 19px; font-weight: 600; border: none; background-color: #4ADE80; color: #09090B;";

    // Стили кнопок Леди Баг (насыщенный фон + белые и чёрные кнопки)
    QString bugWhite = "border-radius: 26px; font-size: 19px; font-weight: 600; border: none; background-color: #FFFFFF; color: #141417;";
    QString bugBlack = "border-radius: 26px; font-size: 19px; font-weight: 600; border: none; background-color: #141417; color: #FFFFFF;";
    QString bugClear = "border-radius: 26px; font-size: 19px; font-weight: 600; border: none; background-color: #FAD2D6; color: #881337;";

    // Пошаговая волна перекрашивания сверху вниз
    for (int r = 0; r < rows.size(); ++r) {
        QTimer::singleShot(r * 140, this, [this, rows, r, toLadybug, catDigit, catOp, catClear, catEqual, bugWhite, bugBlack, bugClear]() {
            for (QWidget *w : rows[r]) {
                if (w == ui->display) {
                    // Оставляем фразу трансформации белой на время анимации
                    w->setStyleSheet("background-color: transparent; border: none; color: #FFFFFF; padding-right: 4px;");
                } else if (w == ui->btnTransform) {
                    if (toLadybug) {
                        ui->btnTransform->setText("🐾");
                        w->setStyleSheet("border-radius: 26px; font-size: 20px; border: none; background-color: #141417; color: #4ADE80;");
                    } else {
                        ui->btnTransform->setText("🐞");
                        w->setStyleSheet("border-radius: 26px; font-size: 20px; border: none; background-color: #F4A6B1; color: #141417;");
                    }
                } else if (w == ui->btnEqual) {
                    w->setStyleSheet(toLadybug ? bugBlack : catEqual);
                } else if (w == ui->btnAdd || w == ui->btnSub || w == ui->btnMul || w == ui->btnDiv) {
                    w->setStyleSheet(toLadybug ? bugBlack : catOp);
                } else if (w == ui->btnClear) {
                    w->setStyleSheet(toLadybug ? bugClear : catClear);
                } else {
                    w->setStyleSheet(toLadybug ? bugWhite : catDigit);
                }
            }
        });
    }

    // Финал волны: применяем общий стиль темы (цифры Леди Баг становятся чёрными)
    QTimer::singleShot(900, this, [this, rows, toLadybug]() {
        for (const auto &row : rows) {
            for (QWidget *w : row) {
                w->setStyleSheet("");
            }
        }

        if (toLadybug) {
            setWindowTitle("Miraculous: Ladybug 🐞");
            ui->btnTransform->setToolTip("Превратиться в Кота Нуара!");
            setStyleSheet(ladybugStyle);
        } else {
            setWindowTitle("Miraculous: Cat Noir 🐾");
            ui->btnTransform->setToolTip("Превратиться в Леди Баг!");
            setStyleSheet(R"(
                QMainWindow, QWidget#centralwidget {
                    background-color: #141518;
                    font-family: 'Segoe UI', Arial, sans-serif;
                }
                QLabel#expressionLabel {
                    color: #6B7280;
                    font-size: 15px;
                    font-weight: 500;
                    padding-right: 6px;
                }
                QLineEdit#display {
                    background-color: transparent;
                    border: none;
                    color: #F9FAFB;
                    padding-right: 4px;
                }
                QPushButton {
                    border-radius: 26px;
                    font-size: 19px;
                    font-weight: 600;
                    border: none;
                    background-color: #222428;
                    color: #F9FAFB;
                }
                QPushButton:hover {
                    background-color: #2E3137;
                }
                QPushButton:pressed {
                    background-color: #3A3E46;
                }
                QPushButton#btnClear {
                    background-color: #361C20;
                    color: #F87171;
                }
                QPushButton#btnClear:hover {
                    background-color: #4A2329;
                }
                QPushButton#btnAdd, QPushButton#btnSub, QPushButton#btnMul, QPushButton#btnDiv {
                    background-color: #22C55E;
                    color: #09090B;
                }
                QPushButton#btnAdd:hover, QPushButton#btnSub:hover, QPushButton#btnMul:hover, QPushButton#btnDiv:hover {
                    background-color: #4ADE80;
                }
                QPushButton#btnEqual {
                    background-color: #4ADE80;
                    color: #09090B;
                }
                QPushButton#btnEqual:hover {
                    background-color: #86EFAC;
                }
                QPushButton#btnTransform {
                    background-color: #F4A6B1;
                    color: #141417;
                    font-size: 20px;
                }
                QPushButton#btnTransform:hover {
                    background-color: #EB7D8C;
                }
            )");
        }

        if (ui->display->text().contains("Тикки") || ui->display->text().contains("Плагг")) {
            if (errorState) {
                setDisplayFont(15);
                ui->display->setText("Катаклизм! Деление на 0");
            } else {
                updateDisplay();
            }
        }
    });
}

void MainWindow::digitClicked() {
    if (errorState) clearClicked();

    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    QString digitValue = clickedButton->text();

    if (waitingForOperand) {
        if (pendingOperator.isEmpty()) {
            ui->expressionLabel->clear();
        }
        currentInput = digitValue;
        waitingForOperand = false;
    } else {
        if (currentInput == "0") {
            currentInput = digitValue;
        } else {
            currentInput += digitValue;
        }
    }

    updateDisplay();
}

void MainWindow::pointClicked() {
    if (errorState) clearClicked();

    if (waitingForOperand) {
        if (pendingOperator.isEmpty()) {
            ui->expressionLabel->clear();
        }
        currentInput = "0.";
        waitingForOperand = false;
    } else if (!currentInput.contains('.')) {
        currentInput += ".";
    }

    updateDisplay();
}

void MainWindow::changeSignClicked() {
    if (errorState) return;

    if (waitingForOperand && !pendingOperator.isEmpty()) {
        currentInput = "0";
        waitingForOperand = false;
    }

    double value = currentInput.toDouble();
    if (value > 0.0) {
        currentInput.prepend("-");
    } else if (value < 0.0) {
        currentInput.remove(0, 1);
    }

    updateDisplay();
}

void MainWindow::operatorClicked() {
    if (errorState) return;

    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    QString clickedOperator = clickedButton->text();
    double operand = currentInput.toDouble();

    if (!pendingOperator.isEmpty()) {
        if (!waitingForOperand) {
            if (!calculate(operand, pendingOperator)) {
                abortOperation();
                return;
            }
            currentInput = QString::number(accumulator, 'g', 12);
        }
    } else {
        accumulator = operand;
    }

    pendingOperator = clickedOperator;
    waitingForOperand = true;
    updateDisplay();
}

void MainWindow::equalClicked() {
    if (errorState) return;

    double operand = currentInput.toDouble();

    if (!pendingOperator.isEmpty()) {
        QString leftStr = QString::number(accumulator, 'g', 12);
        QString fullExpr = leftStr + " " + pendingOperator + " " + currentInput + " =";

        if (!calculate(operand, pendingOperator)) {
            abortOperation();
            return;
        }
        pendingOperator.clear();
        ui->expressionLabel->setText(fullExpr);
    } else {
        accumulator = operand;
    }

    currentInput = QString::number(accumulator, 'g', 12);
    waitingForOperand = true;
    setDisplayFont(30);
    ui->display->setText(currentInput);
}

void MainWindow::clearClicked() {
    accumulator = 0.0;
    pendingOperator.clear();
    currentInput = "0";
    waitingForOperand = true;
    errorState = false;
    ui->expressionLabel->clear();
    updateDisplay();
}

bool MainWindow::calculate(double rightOperand, const QString &op) {
    if (op == "+") {
        accumulator += rightOperand;
    } else if (op == "-") {
        accumulator -= rightOperand;
    } else if (op == "×" || op == "*") {
        accumulator *= rightOperand;
    } else if (op == "/") {
        if (std::abs(rightOperand) < 1e-12) {
            return false;
        }
        accumulator /= rightOperand;
    }
    return true;
}

void MainWindow::abortOperation() {
    clearClicked();
    setDisplayFont(15);
    ui->display->setText("Катаклизм! Деление на 0");
    errorState = true;
}


