#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void digitPressed();

    void clearPressed();

    void dotPressed();

    void minusPressed();

    void on_pushButton_root_clicked();

    void on_pushButton_cos_clicked();

    void on_pushButton_sqrt_clicked();

    void on_pushButton_dB_clicked();

    void on_pushButton_sum_clicked();

    void on_pushButton_sub_clicked();

    void on_pushButton_mult_clicked();

    void on_pushButton_div_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
