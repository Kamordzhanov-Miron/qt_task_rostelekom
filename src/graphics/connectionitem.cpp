#include "connectionitem.h"
#include "basefigureitem.h"

#include <QPen>

ConnectionItem::ConnectionItem(BaseFigureItem* source, BaseFigureItem* target, QGraphicsItem* parent)
    : QGraphicsLineItem(parent)
    , m_source(source)
    , m_target(target)
{
    QPen pen(Qt::black, 2);
    pen.setCosmetic(true);
    setPen(pen);
    setZValue(-1); 
    
    updatePosition();
}

int ConnectionItem::sourceId() const
{
    return m_source ? m_source->id() : -1;
}

int ConnectionItem::targetId() const
{
    return m_target ? m_target->id() : -1;
}

void ConnectionItem::updatePosition()
{
    if (!m_source || !m_target) return;

   
    QPointF sourceCenter = m_source->pos() + QPointF(m_source->figureWidth() / 2, m_source->figureHeight() / 2);
    QPointF targetCenter = m_target->pos() + QPointF(m_target->figureWidth() / 2, m_target->figureHeight() / 2);


    setLine(QLineF(sourceCenter, targetCenter));
}