#include "polygonitem.h"
#include <QPainter>

PolygonItem::PolygonItem(int id, qreal width, qreal height, QGraphicsItem* parent)
    : BaseFigureItem(id, TypePolygon, width, height, parent) {}

void PolygonItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(isSelected() ? Qt::lightGray : Qt::white);
    
    // Рисуем треугольник (как пример многоугольника)
    QPolygonF polygon;
    polygon << QPointF(0, m_height) 
            << QPointF(m_width / 2, 0) 
            << QPointF(m_width, m_height);
    painter->drawPolygon(polygon);
}