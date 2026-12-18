#pragma once

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
 
    static DatabaseManager& instance();


    bool initialize(const QString& dbPath = "rostel.db");

    QSqlDatabase database() const;

private:
    DatabaseManager() = default;
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool createTables();

    QSqlDatabase m_db;
};