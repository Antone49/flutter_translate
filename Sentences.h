#ifndef SENTENCES_H
#define SENTENCES_H

#include "ui_mainwindow.h"
#include <QStandardItemModel>

namespace sentences {

class Sentences : public QObject
{
    Q_OBJECT

public:
    Sentences(QWidget *parent, Ui::MainWindow* ui);

    void reset();
    void addLang(const QString& lang, QMap<QString, QString>& sentences);

    QStandardItemModel* data() { return _model; }

private:
    void onCellEdited(QStandardItem *item);
    void onRowHeaderDoubleClicked(int row);
    void highlightEmptyCells(QStandardItemModel *model);

private:
    Ui::MainWindow* _ui;
    QStandardItemModel* _model;
};

}
#endif
