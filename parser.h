#ifndef PARSER_H
#define PARSER_H

#include <QString>
#include <QStandardItemModel>

class Parser
{
public:
    Parser();

    QString cleanDartMap(const QString &filePath);
    QMap<QString, QString> parseDartMapAsJson(const QString& filePath);
    void saveLanguageToJson(QStandardItemModel* model, int langColumn, const QString& filePath, const QString& lang);

    QString camelCaseLang(const QString& lang);
};

#endif // PARSER_H
