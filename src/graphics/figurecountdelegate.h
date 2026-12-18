#pragma once

#include <QStyledItemDelegate>

class FigureCountDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit FigureCountDelegate(QObject* parent = nullptr);
    ~FigureCountDelegate() = default;

    void paint(QPainter* painter, const QStyleOptionViewItem& option,
               const QModelIndex& index) const override;

    QSize sizeHint(const QStyleOptionViewItem& option,
                   const QModelIndex& index) const override;

private:
    void drawFigureIcon(QPainter* painter, const QRect& rect, int figureType) const;
};