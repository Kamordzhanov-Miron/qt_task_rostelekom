#include "ellipseitem.h"
#include <QPainter>

EllipseItem::EllipseItem(int id, qreal width, qreal height, QGraphicsItem* parent)
    : BaseFigureItem(id, TypeEllipse, width, height, parent) {}

void EllipseItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(isSelected() ? Qt::lightGray : Qt::white);
    painter->drawEllipse(0, 0, m_width, m_height);
}