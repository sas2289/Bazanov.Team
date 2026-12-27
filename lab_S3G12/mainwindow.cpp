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
                    "(101,'\u041e\u0440\u043b\u043e\u0432\u0430 \u0410\u043d\u043d\u0430 \u0418\u0433\u043e\u0440\u0435\u0432\u043d\u0430','\u0418\u0422-21',2,4.5),"
                    "(102,'\u0411\u0435\u043b\u043e\u0432 \u0418\u043b\u044c\u044f \u041e\u043b\u0435\u0433\u043e\u0432\u0438\u0447','\u0418\u0421-11',1,3.8),"
                    "(103,'\u041a\u0438\u043c \u041c\u0430\u0440\u0438\u044f \u041f\u0430\u0432\u043b\u043e\u0432\u043d\u0430','\u0418\u0422-31',3,4.9),"
                    "(104,'\u0417\u0430\u0439\u0446\u0435\u0432 \u041b\u0435\u0432 \u0410\u043d\u0434\u0440\u0435\u0435\u0432\u0438\u0447','\u0418\u0422-21',2,4.1),"
                    "(105,'\u0421\u043e\u043a\u043e\u043b\u043e\u0432\u0430 \u0415\u0432\u0430 \u0420\u043e\u043c\u0430\u043d\u043e\u0432\u043d\u0430','\u0418\u0421-41',4,4.7)")) {
            db.rollback();
            { error(q.lastError().text()); return; }
        }
        if (!db.commit()) { error(db.lastError().text()); return; }
    }
    model = new QSqlTableModel(this, db);
    model->setTable("Students");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    QStringList labels = {"ID", "\u0424\u0418\u041e", "\u0413\u0440\u0443\u043f\u043f\u0430", "\u041a\u0443\u0440\u0441", "\u0421\u0440\u0435\u0434\u043d\u0438\u0439 \u0431\u0430\u043b\u043b"};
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
    QMessageBox::warning(this, "\u0423\u043d\u0438\u0432\u0435\u0440\u0441\u0438\u0442\u0435\u0442", text);
}

void MainWindow::refresh(QString filter, int column)
{
    model->setSort(column, Qt::DescendingOrder);
    model->setFilter(filter);
    if (!model->select()) { error(model->lastError().text()); return; }
    while (model->canFetchMore()) model->fetchMore();
    QString mode = "\u0412\u0441\u0435 \u0437\u0430\u043f\u0438\u0441\u0438 \u0431\u0435\u0437 \u0441\u043e\u0440\u0442\u0438\u0440\u043e\u0432\u043a\u0438";
    if (column == 4) mode = "\u0412\u0441\u0435 \u0437\u0430\u043f\u0438\u0441\u0438 \u043f\u043e \u0443\u0431\u044b\u0432\u0430\u043d\u0438\u044e \u0431\u0430\u043b\u043b\u0430";
    if (filter == "course = 2") mode = "\u0412\u0442\u043e\u0440\u043e\u0439 \u043a\u0443\u0440\u0441";
    if (filter == "grade >= 4.5") mode = "\u0421\u0440\u0435\u0434\u043d\u0438\u0439 \u0431\u0430\u043b\u043b \u043e\u0442 4,5";
    ui->status->setText(mode + "   |   \u0417\u0430\u043f\u0438\u0441\u0435\u0439: " + QString::number(model->rowCount()));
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
        { error("\u0423\u043a\u0430\u0436\u0438\u0442\u0435 \u043f\u043e\u043b\u043e\u0436\u0438\u0442\u0435\u043b\u044c\u043d\u044b\u0439 ID, \u0424\u0418\u041e, \u0433\u0440\u0443\u043f\u043f\u0443, \u043a\u0443\u0440\u0441 \u043e\u0442 1 \u0434\u043e 6 \u0438 \u0431\u0430\u043b\u043b \u043e\u0442 0 \u0434\u043e 5."); return; }
    QSqlQuery q(db);
    q.prepare("INSERT INTO Students(id,fullname,grp,course,grade) VALUES(?,?,?,?,?)");
    q.addBindValue(id);
    q.addBindValue(name);
    q.addBindValue(group);
    q.addBindValue(course);
    q.addBindValue(grade);
    if (!q.exec()) {
        if (q.lastError().text().contains("UNIQUE")) { error("\u0422\u0430\u043a\u043e\u0439 ID \u0443\u0436\u0435 \u0441\u0443\u0449\u0435\u0441\u0442\u0432\u0443\u0435\u0442."); return; }
        { error(q.lastError().text()); return; }
    }
    refresh();
    ui->status->setText(QString("\u0414\u043e\u0431\u0430\u0432\u043b\u0435\u043d\u0430 \u0437\u0430\u043f\u0438\u0441\u044c \u0441 ID %1").arg(id));
}

void MainWindow::on_removeButton_clicked()
{
    int id = ui->idEdit->text().toInt();
    if (id < 1) { error("\u0412\u0432\u0435\u0434\u0438\u0442\u0435 ID \u0437\u0430\u043f\u0438\u0441\u0438."); return; }
    QSqlQuery q(db);
    q.prepare("DELETE FROM Students WHERE id = ?");
    q.addBindValue(id);
    if (!q.exec()) { error(q.lastError().text()); return; }
    if (!q.numRowsAffected()) { error("\u0422\u0430\u043a\u043e\u0433\u043e ID \u043d\u0435\u0442 \u0432 \u0431\u0430\u0437\u0435."); return; }
    refresh();
    ui->status->setText(QString("\u0423\u0434\u0430\u043b\u0435\u043d\u0430 \u0437\u0430\u043f\u0438\u0441\u044c \u0441 ID %1").arg(id));
}
