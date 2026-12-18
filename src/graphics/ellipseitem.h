#pragma once
#include "basefigureitem.h"

class EllipseItem : public BaseFigureItem
{
public:
    EllipseItem(int id, qreal width, qreal height, QGraphicsItem* parent = nullptr);
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
};