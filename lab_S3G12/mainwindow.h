#pragma once
#include <QMainWindow>
#include <QtSql>

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_removeButton_clicked();
    void on_allButton_clicked();
    void on_courseButton_clicked();
    void on_gradeButton_clicked();
    void on_sortButton_clicked();

private:
    Ui::MainWindow *ui;
    QSqlDatabase db;
    QSqlTableModel *model = nullptr;
    void refresh(QString filter = QString(), int column = -1);
    void error(QString text);
};
