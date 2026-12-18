#include "figurecountdelegate.h"
#include "basefigureitem.h"

#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QPolygonF>
#include <QApplication>
#include <QStyle>

FigureCountDelegate::FigureCountDelegate(QObject* parent)
    : QStyledItemDelegate(parent)
{
}

QSize FigureCountDelegate::sizeHint(const QStyleOptionViewItem& option,
                                    const QModelIndex& index) const
{
    Q_UNUSED(index);
    return QSize(option.rect.width(), 40);
}

void FigureCountDelegate::paint(QPainter* painter,
                                const QStyleOptionViewItem& option,
                                const QModelIndex& index) const
{
    int typeCount = index.data().toInt();
    int figureType = index.sibling(index.row(), 1).data().toInt();

    int iconsToDraw = 1;
    if (typeCount >= 4 && typeCount <= 10) {
        iconsToDraw = 2;
    } else if (typeCount > 10) {
        iconsToDraw = 3;
    }

    // Рисуем фон ячейки
    QStyleOptionViewItem opt = option;
    initStyleOption(&opt, index);
    if (opt.widget) {
        opt.widget->style()->drawControl(QStyle::CE_ItemViewItem, &opt, painter, opt.widget);
    }

    // Область для иконок
    QRect cellRect = option.rect;
    int iconSize = qMin(cellRect.height() - 6, 30);
    int spacing = 4;
    int totalWidth = iconsToDraw * iconSize + (iconsToDraw - 1) * spacing;
    int startX = cellRect.left() + (cellRect.width() - totalWidth) / 2;
    int startY = cellRect.top() + (cellRect.height() - iconSize) / 2;

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    for (int i = 0; i < iconsToDraw; ++i) {
        QRect iconRect(startX + i * (iconSize + spacing), startY, iconSize, iconSize);
        drawFigureIcon(painter, iconRect, figureType);
    }

    painter->restore();
}

void FigureCountDelegate::drawFigureIcon(QPainter* painter, const QRect& rect, int figureType) const
{
    painter->setPen(QPen(Qt::black, 1.5));
    painter->setBrush(QBrush(QColor(200, 220, 255)));

    switch (figureType) {
    case BaseFigureItem::TypeRect:
        painter->drawRect(rect);
        break;

    case BaseFigureItem::TypeEllipse:
        painter->drawEllipse(rect);
        break;

    case BaseFigureItem::TypePolygon: {
        QPolygonF polygon;
        polygon << QPointF(rect.left(), rect.bottom())
                << QPointF(rect.center().x(), rect.top())
                << QPointF(rect.right(), rect.bottom());
        painter->drawPolygon(polygon);
        break;
    }

    default:
        painter->drawRect(rect);
        break;
    }
}