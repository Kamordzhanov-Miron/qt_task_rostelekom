#pragma once
#include "basefigureitem.h"

class RectItem : public BaseFigureItem
{
public:
    RectItem(int id, qreal width, qreal height, QGraphicsItem* parent = nullptr);
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
};