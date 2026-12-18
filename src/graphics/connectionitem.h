#pragma once

#include <QGraphicsLineItem>
#include <QPointF>

class BaseFigureItem;

class ConnectionItem : public QGraphicsLineItem
{
public:
    ConnectionItem(BaseFigureItem* source, BaseFigureItem* target, QGraphicsItem* parent = nullptr);
    ~ConnectionItem() = default;

    // Геттеры
    BaseFigureItem* sourceFigure() const { return m_source; }
    BaseFigureItem* targetFigure() const { return m_target; }
    int sourceId() const;
    int targetId() const;

    // Обновление линии при перемещении фигур
    void updatePosition();

private:
    BaseFigureItem* m_source;
    BaseFigureItem* m_target;
};