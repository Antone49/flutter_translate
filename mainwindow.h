#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Sentences.h"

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

    void load(const QString& path);

    void onLoad();
    void onReload();
    void onWrite();

    void saveSettings();
    void loadSettings();

private:
    Ui::MainWindow *ui;
    QString _path;
    sentences::Sentences* _sentences;
};
#endif // MAINWINDOW_H
