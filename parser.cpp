#include "parser.h"

#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <qstandarditemmodel.h>

Parser::Parser() {

}

QString Parser::cleanDartMap(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open file:" << file.errorString();
        return {};
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    // Remove 'final Map<String, String> enUs =' at the start
    int start = content.indexOf('{');
    if (start < 0) return {};

    // Remove trailing semicolon at the end
    int end = content.lastIndexOf('}');
    if (end < 0) return {};

    QString jsonContent = content.mid(start, end - start + 1);

    // ✅ Remove trailing comma before closing brace
    jsonContent.replace(QRegularExpression(",\\s*}"), "}");

    // ✅ Remove possible trailing semicolon after }
    if (jsonContent.endsWith(";")) {
        jsonContent.chop(1);
    }

    return jsonContent;
}

QMap<QString, QString> Parser::parseDartMapAsJson(const QString &filePath) {
    QString jsonText = cleanDartMap(filePath);
    if (jsonText.isEmpty()) return {};

    QJsonDocument doc = QJsonDocument::fromJson(jsonText.toUtf8());
    if (!doc.isObject()) {
        qWarning() << "Invalid JSON content";
        return {};
    }

    QJsonObject obj = doc.object();
    QMap<QString, QString> translations;
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        translations[it.key()] = it.value().toString();
    }
    return translations;
}

void Parser::saveLanguageToJson(QStandardItemModel *model, int langColumn, const QString& filePath, const QString& lang) {
    if (!model || langColumn < 1 || langColumn >= model->columnCount()) {
        qWarning() << "Invalid language column:" << langColumn;
        return;
    }

    QJsonObject langObj;

    for (int r = 0; r < model->rowCount(); ++r) {
        QStandardItem *idItem   = model->item(r, 0);              // first column = ID (key)
        QStandardItem *langItem = model->item(r, langColumn);     // language text

        if (!idItem) continue;

        QString key = idItem->text();
        QString value = langItem ? langItem->text() : "";

        langObj.insert(key, value);
    }

    QJsonDocument doc(langObj);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Failed to open file for writing:" << file.errorString();
        return;
    }

    QString langVar = camelCaseLang(lang);
    file.write(QString("final Map<String, String> " + langVar + " = ").toUtf8());

    QByteArray jsonData = doc.toJson(QJsonDocument::Indented);
    if (jsonData.endsWith('\n'))
        jsonData.chop(1);

    file.write(jsonData);

    file.write(QString(";\n").toUtf8());
    file.close();

    qDebug() << "Language exported to:" << filePath;
}

QString Parser::camelCaseLang(const QString& lang) {
    QStringList parts = lang.split('_', Qt::SkipEmptyParts);
    if (parts.isEmpty()) return lang;

    QString result = parts[0].toLower(); // first part lowercase
    for (int i = 1; i < parts.size(); ++i) {
        QString part = parts[i];
        if (!part.isEmpty()) {
            part = part.toUpper();    // capitalize first letter
            result += part;
        }
    }
    return result;
}
