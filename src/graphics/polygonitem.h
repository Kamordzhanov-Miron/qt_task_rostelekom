#pragma once
#include "basefigureitem.h"

class PolygonItem : public BaseFigureItem
{
public:
    PolygonItem(int id, qreal width, qreal height, QGraphicsItem* parent = nullptr);
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
};