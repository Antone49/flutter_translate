#include "Sentences.h"
#include <QStandardItem>
#include <QMessageBox>

namespace sentences {

Sentences::Sentences(QWidget *parent, Ui::MainWindow* ui) :
    QObject(parent),
    _ui(ui),
    _model(new QStandardItemModel(0, 0, this))
{
    _ui->tableView->setModel(_model);
    connect(_model, &QStandardItemModel::itemChanged, this, &Sentences::onCellEdited);
    connect(ui->tableView->verticalHeader(), &QHeaderView::sectionDoubleClicked,
            this, &Sentences::onRowHeaderDoubleClicked);
}

void Sentences::reset() {

    _model->clear();

    _model->insertColumn(0);

    // Set column headers
    _model->setHeaderData(0, Qt::Horizontal, "ID");
    _ui->tableView->show();
}

void Sentences::onCellEdited(QStandardItem *item) {
    if (!item) return;

    highlightEmptyCells(_model);
}

void Sentences::onRowHeaderDoubleClicked(int row) {
    if (row < 0 || row >= _model->rowCount()) return;

    QMessageBox::StandardButton reply = QMessageBox::question(
        nullptr,                                // QWidget* parent
        "Delete row",                        // title
        "Are you sure you want to delete this row?", // message
        QMessageBox::Yes | QMessageBox::No,  // buttons
        QMessageBox::No                      // default button
        );

    if (reply == QMessageBox::Yes) {
        _model->removeRow(row);
    }
}

void Sentences::addLang(const QString& lang, QMap<QString, QString>& sentences) {
    int colCount = _model->columnCount();

    // Add new column for the language
    _model->insertColumn(colCount);
    _model->setHeaderData(colCount, Qt::Horizontal, lang);

    for (auto it = sentences.begin(); it != sentences.end(); ++it) {
        QString id = it.key();
        QString value = it.value();

        // Find row with this ID
        int rowIndex = -1;
        for (int row = 0; row < _model->rowCount(); ++row) {
            if (_model->item(row, 0)->text() == id) {
                rowIndex = row;
                break;
            }
        }

        // If ID does not exist, add a new row
        if (rowIndex == -1) {
            QList<QStandardItem*> newRow;

            // First column is ID
            newRow << new QStandardItem(id);

            // Fill existing language columns with empty strings
            for (int c = 1; c < _model->columnCount(); ++c) {
                if (c == colCount) {
                    newRow << new QStandardItem(value); // new language column
                } else {
                    newRow << new QStandardItem("");
                }
            }

            _model->appendRow(newRow);
        } else {
            // ID exists, just fill the language column
            _model->setItem(rowIndex, colCount, new QStandardItem(value));
        }
    }

    _model->sort(0, Qt::AscendingOrder);
    highlightEmptyCells(_model);
}

void Sentences::highlightEmptyCells(QStandardItemModel *model) {
    for (int r = 0; r < model->rowCount(); ++r) {
        for (int c = 0; c < model->columnCount(); ++c) {
            QStandardItem *item = model->item(r, c);
            if (!item) continue;

            if (item->text().trimmed().isEmpty()) {
                // Set background color for empty cell
                item->setBackground(QBrush(QColor(255, 75, 75))); // light red
            } else {
                item->setBackground(QBrush());
            }
        }
    }
}

}
