#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    resize(1000, 540);
    ui->outer->setContentsMargins(18,14,18,14);
    ui->outer->setSpacing(12);
    ui->content->setSpacing(18);
    setStyleSheet("QWidget{font-size:15px;color:#173451;}"
        "#centralwidget{background:#f4f7fb;} #heading{font-size:24px;font-weight:bold;}"
        "QTableView,QLineEdit{background:white;border:1px solid #cedae6; padding:5px;}"
        "QTableView{alternate-background-color:#f0f6fa;selection-background-color:#c2e7f4;selection-color:#173451;}"
        "QHeaderView::section{background:#254965;color:white;padding:7px;border:none;}"
        "QPushButton{background:#e1ebf4;border-radius:5px;padding:9px;}"
        "#addButton{background:#096b70;color:white;} #removeButton{color:#932d35;background:#f9e6e6;}"
        "QPushButton:hover{border:1px solid #488b98;padding:8px;} #status{color:#11696b;}");
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(QDir::home().filePath("University_S3G12.sqlite"));
    ui->centralwidget->setEnabled(false);
    if (!db.open()) { error(db.lastError().text()); return; }
    if (!db.tables().contains("Students")) {
        QSqlQuery q(db);
        if (!db.transaction()) { error(db.lastError().text()); return; }
        if (!q.exec("CREATE TABLE Students("
                    "id INTEGER PRIMARY KEY CHECK(id>0),"
                    "fullname TEXT NOT NULL CHECK(length(trim(fullname))>0),"
                    "grp TEXT NOT NULL CHECK(length(trim(grp))>0),"
                    "course INTEGER NOT NULL CHECK(course BETWEEN 1 AND 6 AND typeof(course)='integer'),"
                    "grade REAL NOT NULL CHECK(grade BETWEEN 0 AND 5))") ||
            !q.exec("INSERT INTO Students VALUES "
                    "(101,'Орлова Анна Игоревна','ИТ-21',2,4.5),"
                    "(102,'Белов Илья Олегович','ИС-11',1,3.8),"
                    "(103,'Ким Мария Павловна','ИТ-31',3,4.9),"
                    "(104,'Зайцев Лев Андреевич','ИТ-21',2,4.1),"
                    "(105,'Соколова Ева Романовна','ИС-41',4,4.7)")) {
            db.rollback();
            { error(q.lastError().text()); return; }
        }
        if (!db.commit()) { error(db.lastError().text()); return; }
    }
    model = new QSqlTableModel(this, db);
    model->setTable("Students");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    QStringList labels = {"ID", "ФИО", "Группа", "Курс", "Средний балл"};
    for (int i=0; i<labels.size(); ++i)
        model->setHeaderData(i, Qt::Horizontal, labels[i]);
    auto table = ui->tableView;
    table->setModel(model);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(37);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    ui->centralwidget->setEnabled(true);
    refresh();
}

MainWindow::~MainWindow()
{
    delete model;
    db.close();
    delete ui;
}

void MainWindow::error(QString text)
{
    QMessageBox::warning(this, "Университет", text);
}

void MainWindow::refresh(QString filter, int column)
{
    model->setSort(column, Qt::DescendingOrder);
    model->setFilter(filter);
    if (!model->select()) { error(model->lastError().text()); return; }
    while (model->canFetchMore()) model->fetchMore();
    QString mode = "Все записи без сортировки";
    if (column == 4) mode = "Все записи по убыванию балла";
    if (filter == "course = 2") mode = "Второй курс";
    if (filter == "grade >= 4.5") mode = "Средний балл от 4,5";
    ui->status->setText(mode + "   |   Записей: " + QString::number(model->rowCount()));
}

void MainWindow::on_allButton_clicked() { refresh(); }
void MainWindow::on_courseButton_clicked() { refresh("course = 2"); }
void MainWindow::on_gradeButton_clicked() { refresh("grade >= 4.5"); }
void MainWindow::on_sortButton_clicked() { refresh(QString(), 4); }

void MainWindow::on_addButton_clicked()
{
    int id = ui->idEdit->text().toInt();
    QString name = ui->nameEdit->text().simplified();
    QString group = ui->groupEdit->text().trimmed();
    int course = ui->courseEdit->text().toInt();
    bool ok;
    double grade = ui->gradeEdit->text().replace(',', '.').toDouble(&ok);
    if (id < 1 || name.isEmpty() || group.isEmpty() || course<1 || course>6 ||
        !ok || !qIsFinite(grade) || grade<0 || grade>5)
        { error("Укажите положительный ID, ФИО, группу, курс от 1 до 6 и балл от 0 до 5."); return; }
    QSqlQuery q(db);
    q.prepare("INSERT INTO Students(id,fullname,grp,course,grade) VALUES(?,?,?,?,?)");
    q.addBindValue(id);
    q.addBindValue(name);
    q.addBindValue(group);
    q.addBindValue(course);
    q.addBindValue(grade);
    if (!q.exec()) {
        if (q.lastError().text().contains("UNIQUE")) { error("Такой ID уже существует."); return; }
        { error(q.lastError().text()); return; }
    }
    refresh();
    ui->status->setText(QString("Добавлена запись с ID %1").arg(id));
}

void MainWindow::on_removeButton_clicked()
{
    int id = ui->idEdit->text().toInt();
    if (id < 1) { error("Введите ID записи."); return; }
    QSqlQuery q(db);
    q.prepare("DELETE FROM Students WHERE id = ?");
    q.addBindValue(id);
    if (!q.exec()) { error(q.lastError().text()); return; }
    if (!q.numRowsAffected()) { error("Такого ID нет в базе."); return; }
    refresh();
    ui->status->setText(QString("Удалена запись с ID %1").arg(id));
}
