#include "rectitem.h"
#include <QPainter>

RectItem::RectItem(int id, qreal width, qreal height, QGraphicsItem* parent)
    : BaseFigureItem(id, TypeRect, width, height, parent) {}

void RectItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(isSelected() ? Qt::lightGray : Qt::white);
    painter->drawRect(0, 0, m_width, m_height);
}