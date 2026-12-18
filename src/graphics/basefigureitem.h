#pragma once

#include <QGraphicsItem>
#include <QList>

class ConnectionItem;

class BaseFigureItem : public QGraphicsItem
{
public:
    enum FigureType { TypeRect = 0, TypeEllipse = 1, TypePolygon = 2 };

    BaseFigureItem(int id, FigureType type, qreal width, qreal height, QGraphicsItem* parent = nullptr);
    virtual ~BaseFigureItem() = default;

    int id() const { return m_id; }
    FigureType figureType() const { return m_type; }
    qreal figureWidth() const { return m_width; }
    qreal figureHeight() const { return m_height; }

    void addConnection(ConnectionItem* connection);
    void removeConnection(ConnectionItem* connection);
    const QList<ConnectionItem*>& connections() const { return m_connections; }

    void updatePositionInDb();

    QRectF boundingRect() const override;
    
    virtual void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override = 0;

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;

    // ИЗМЕНЕНО: перенесено из private в protected
    qreal m_width;
    qreal m_height;

private:
    int m_id;
    FigureType m_type;
    
    QList<ConnectionItem*> m_connections;
};