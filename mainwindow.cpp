#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "parser.h"
#include <QDir>
#include <QFileDialog>
#include <QSettings>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),
    _path("")
{
    ui->setupUi(this);
    _sentences = new sentences::Sentences(this, ui);

    connect(ui->pushButtonLoad, &QPushButton::clicked, this, &MainWindow::onLoad);
    connect(ui->pushButtonReload, &QPushButton::clicked, this, &MainWindow::onReload);
    connect(ui->pushButtonWrite, &QPushButton::clicked, this, &MainWindow::onWrite);

    loadSettings();
    if(_path.isEmpty() == false) {
        load(_path);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::load(const QString& path) {

    QDir dir(path);
    if (!dir.exists()) {
        qWarning() << "Folder does not exist:" << path;
        return;
    }

    _sentences->reset();

    QStringList subdirs = dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &subdir : subdirs) {

        QDir dirLang(path + "/" + subdir);
        QStringList files = dirLang.entryList(QStringList() << "*.dart", QDir::Files);
        for (const QString &file : files) {
            qDebug() << dirLang.path() + "/" + file;

            QMap<QString, QString> elements = Parser().parseDartMapAsJson(dirLang.path() + "/" + file);
            _sentences->addLang(subdir, elements);
        }
    }

    statusBar()->showMessage(_path);
}

void MainWindow::onLoad() {
    QString folderPath = QFileDialog::getExistingDirectory(
        this,
        "Select Translations Folder",
        QDir::currentPath()
        );

    if (!folderPath.isEmpty()) {
        _path = folderPath;
        saveSettings();

        load(_path);
    }
}

void MainWindow::onReload() {
    load(_path);
}

void MainWindow::onWrite() {

    QStandardItemModel* data = _sentences->data();
    qDebug() << data->columnCount();

    for(size_t i = 1; i < data->columnCount(); i++) {
        qDebug() << i;


        QString lang = data->headerData(i, Qt::Horizontal).toString();
        if (lang.isEmpty()) continue;

      QString filePath = _path + "/" + lang + "/" + lang + "_translations.dart";
        //  QString filePath = "/tmp/" + lang + "_translations.dart";
        qDebug() << filePath;

        Parser().saveLanguageToJson(data, i, filePath, lang);
    }

}

void MainWindow::saveSettings() {
    QSettings settings("MyCompany", "MyApp");  // org + app name

    settings.setValue("path", _path);

    qDebug() << "Settings saved!";
}

void MainWindow::loadSettings() {
    QSettings settings("MyCompany", "MyApp");

    _path = settings.value("path", "").toString();
    qDebug() << "Settings Loaded";
}
