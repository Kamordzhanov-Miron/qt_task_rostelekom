#include "databasemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

QSqlDatabase DatabaseManager::database() const
{
    return m_db;
}

bool DatabaseManager::initialize(const QString& dbPath)
{
    // Создаём соединение с именем "rostel_conn"
    m_db = QSqlDatabase::addDatabase("QSQLITE", "rostel_conn");
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qCritical() << "Не удалось открыть БД:" << m_db.lastError().text();
        return false;
    }

    qDebug() << "БД успешно открыта:" << dbPath;
    return createTables();
}

bool DatabaseManager::createTables()
{
    QSqlQuery q(m_db);

    // Таблица фигур
    // type_count — общее количество фигур данного типа (обновляется при добавлении/удалении)
    const QString createFigures = R"(
        CREATE TABLE IF NOT EXISTS figures (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            type        INTEGER NOT NULL,  -- 0: прямоугольник, 1: эллипс, 2: многоугольник
            width       REAL    NOT NULL DEFAULT 100,
            height      REAL    NOT NULL DEFAULT 80,
            pos_x       REAL    NOT NULL DEFAULT 0,
            pos_y       REAL    NOT NULL DEFAULT 0,
            type_count  INTEGER NOT NULL DEFAULT 1
        );
    )";

    // Таблица связей (нормализованная схема)
    // ON DELETE CASCADE — при удалении фигуры все её связи удалятся автоматически
    const QString createConnections = R"(
        CREATE TABLE IF NOT EXISTS connections (
            id         INTEGER PRIMARY KEY AUTOINCREMENT,
            source_id  INTEGER NOT NULL,
            target_id  INTEGER NOT NULL,
            FOREIGN KEY(source_id) REFERENCES figures(id) ON DELETE CASCADE,
            FOREIGN KEY(target_id) REFERENCES figures(id) ON DELETE CASCADE,
            UNIQUE(source_id, target_id)
        );
    )";

    // Включаем поддержку внешних ключей в SQLite (по умолчанию выключена)
    if (!q.exec("PRAGMA foreign_keys = ON;")) {
        qWarning() << "Не удалось включить foreign_keys:" << q.lastError().text();
    }

    if (!q.exec(createFigures)) {
        qCritical() << "Ошибка создания таблицы figures:" << q.lastError().text();
        return false;
    }

    if (!q.exec(createConnections)) {
        qCritical() << "Ошибка создания таблицы connections:" << q.lastError().text();
        return false;
    }

    qDebug() << "Таблицы figures и connections готовы.";
    return true;
}