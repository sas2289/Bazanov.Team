#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QMessageBox"
#include "cmath"
#include "QPushButton"
#include "QLineEdit"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->lineEdit->setFocusPolicy(Qt::StrongFocus);
    ui->lineEdit_2->setFocusPolicy(Qt::StrongFocus);

    QPushButton *Buttons[] = {
        ui->Button0, ui->Button1, ui->Button2,
        ui->Button3, ui->Button4, ui->Button5,
        ui->Button6, ui->Button7, ui->Button8,
        ui->Button9
    };

    for (QPushButton *Button : Buttons)
    {
        Button->setFocusPolicy(Qt::NoFocus);
        connect(Button, &QPushButton::clicked, this, &MainWindow::digitPressed);
    }
    ui->ButtonClear->setFocusPolicy(Qt::NoFocus);
    ui->ButtonDot->setFocusPolicy(Qt::NoFocus);
    ui->ButtonMinus->setFocusPolicy(Qt::NoFocus);

    connect(ui->ButtonClear, &QPushButton::clicked,
            this, &MainWindow::clearPressed);

    connect(ui->ButtonDot, &QPushButton::clicked,
            this, &MainWindow::dotPressed);

    connect(ui->ButtonMinus, &QPushButton::clicked,
            this, &MainWindow::minusPressed);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_sum_clicked()
{
    bool ok1, ok2;

    double x = ui->lineEdit->text().toDouble(&ok1);
    double n = ui->lineEdit_2->text().toDouble(&ok2);

    double result = x+n;

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::on_pushButton_sub_clicked()
{
    bool ok1, ok2;

    double x = ui->lineEdit->text().toDouble(&ok1);
    double n = ui->lineEdit_2->text().toDouble(&ok2);

    double result = x-n;

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::on_pushButton_mult_clicked()
{
    bool ok1, ok2;

    double x = ui->lineEdit->text().toDouble(&ok1);
    double n = ui->lineEdit_2->text().toDouble(&ok2);

    double result = x*n;

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::on_pushButton_div_clicked()
{
    bool ok1, ok2;

    double x = ui->lineEdit->text().toDouble(&ok1);
    double n = ui->lineEdit_2->text().toDouble(&ok2);

    if (!ok2 || n == 0)
    {
        QMessageBox::warning(this, "Ошибка",
                             "Введите число не равное нулю");
        return;
    }

    double result = x/n;

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::on_pushButton_root_clicked()
{
    bool ok1, ok2;

    double x = ui->lineEdit->text().toDouble(&ok1);
    double n = ui->lineEdit_2->text().toDouble(&ok2);

    if (!ok1 || !ok2 || x < 0 || n <= 0)
    {
        QMessageBox::warning(this, "Ошибка",
                             "Введите корректные значения!");
        return;
    }

    double result = pow(x, 1.0 / n);

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::on_pushButton_cos_clicked()
{
    bool ok;

    double x = ui->lineEdit->text().toDouble(&ok);

    if (!ok)
    {
        QMessageBox::warning(this, "Ошибка",
                             "Введите корректное число!");
        return;
    }

    double result = cos(x);

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::on_pushButton_sqrt_clicked()
{
    bool ok;

    double x = ui->lineEdit->text().toDouble(&ok);

    if (!ok || x < 0)
    {
        QMessageBox::warning(this, "Ошибка",
                             "Введите число не меньше нуля!");
        return;
    }

    double result = sqrt(x);

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::on_pushButton_dB_clicked()
{
    bool ok1, ok2;

    double u1 = ui->lineEdit->text().toDouble(&ok1);
    double u2 = ui->lineEdit_2->text().toDouble(&ok2);

    if (!ok1 || !ok2 || u1 <= 0 || u2 <= 0)
    {
        QMessageBox::warning(this, "Ошибка",
                             "Значения должны быть больше нуля!");
        return;
    }

    double result = 20 * log10(u1 / u2);

    ui->lineEdit_3->setText(QString::number(result));
}


void MainWindow::digitPressed()
{
    QPushButton *Button = qobject_cast<QPushButton*>(sender());

    if (!Button)
        return;

    QLineEdit *field = nullptr;

    if (ui->lineEdit_2->hasFocus())
        field = ui->lineEdit_2;
    else
        field = ui->lineEdit;
    field->insert(Button->text());
}

void MainWindow::clearPressed()
{
    if (ui->lineEdit_2->hasFocus())
        ui->lineEdit_2->clear();
    else
        ui->lineEdit->clear();
}

void MainWindow::dotPressed()
{
    QLineEdit *field = ui->lineEdit_2->hasFocus()
    ? ui->lineEdit_2 : ui->lineEdit;

    if (!field->text().contains("."))
        field->insert(".");
}

void MainWindow::minusPressed()
{
    QLineEdit *field = ui->lineEdit_2->hasFocus()
    ? ui->lineEdit_2 : ui->lineEdit;

    if (field->text().isEmpty())
        field->insert("-");
}
