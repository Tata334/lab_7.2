#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QMediaPlayer>
#include <QAudioOutput>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void digitClicked();
    void pointClicked();
    void changeSignClicked();
    void operatorClicked();
    void equalClicked();
    void clearClicked();
    void transformClicked();

private:
    Ui::MainWindow *ui;

    QMediaPlayer *player;
    QAudioOutput *audioOutput;

    double accumulator;
    QString pendingOperator;
    QString currentInput;
    bool waitingForOperand;
    bool errorState;
    bool isLadybugMode;
    QString ladybugStyle;

    bool calculate(double rightOperand, const QString &op);
    void abortOperation();
    void updateDisplay();
    void setDisplayFont(int pointSize);
    void animateThemeWave(bool toLadybug);
};

#endif // MAINWINDOW_H

