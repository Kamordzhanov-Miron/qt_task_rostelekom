#include "basefigureitem.h"
#include "connectionitem.h"
#include "database/databasemanager.h"

#include <QPainter>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

BaseFigureItem::BaseFigureItem(int id, FigureType type, qreal width, qreal height, QGraphicsItem* parent)
    : QGraphicsItem(parent)
    , m_id(id)
    , m_type(type)
    , m_width(width)
    , m_height(height)
{
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
}

QRectF BaseFigureItem::boundingRect() const
{
    return QRectF(0, 0, m_width, m_height).adjusted(-2, -2, 2, 2);
}

QVariant BaseFigureItem::itemChange(GraphicsItemChange change, const QVariant& value)
{
    if (change == QGraphicsItem::ItemPositionHasChanged) {
        updatePositionInDb();
        
        for (ConnectionItem* connection : m_connections) {
            if (connection) {
                connection->updatePosition();
            }
        }
    }
    return QGraphicsItem::itemChange(change, value);
}

void BaseFigureItem::updatePositionInDb()
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare("UPDATE figures SET pos_x = :x, pos_y = :y WHERE id = :id");
    q.bindValue(":x", pos().x());
    q.bindValue(":y", pos().y());
    q.bindValue(":id", m_id);
    
    if (!q.exec()) {
        qWarning() << "Ошибка обновления позиции фигуры (id=" << m_id << "):" << q.lastError().text();
    }
}

void BaseFigureItem::addConnection(ConnectionItem* connection)
{
    if (connection && !m_connections.contains(connection)) {
        m_connections.append(connection);
    }
}

void BaseFigureItem::removeConnection(ConnectionItem* connection)
{
    m_connections.removeAll(connection);
}