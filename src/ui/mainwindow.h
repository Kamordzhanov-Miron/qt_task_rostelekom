#pragma once

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QToolBar>
#include <QAction>
#include <QMap>
#include <QMessageBox>
#include <QTableView>
#include <QSqlTableModel>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>

class BaseFigureItem;
class FigureCountDelegate;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() = default;

private slots:
    void addRect();
    void addEllipse();
    void addPolygon();
    void toggleConnectionMode(bool checked);
    void onSelectionChanged();

    // Слоты для таблицы
    void applyFilters();
    void deleteSelectedFigure();
    void onTableDoubleClicked(const QModelIndex& index);
    void clearDatabase();

private:
    void loadFiguresFromDb();
    void loadConnectionsFromDb();
    void addFigureToScene(int id, int type, qreal x, qreal y, qreal w, qreal h);
    void createConnection(BaseFigureItem* source, BaseFigureItem* target);
    void setupTableView(QVBoxLayout* layout);
    void setupFilters(QVBoxLayout* layout);

    // Обновление счётчика типа
    void updateTypeCount(int type);
    void updateAllTypeCounts();

    int getRandomInt(int min, int max);

    BaseFigureItem* m_selectedFigure = nullptr;
    bool m_connectionMode = false;

    QGraphicsScene* m_scene;
    QGraphicsView* m_view;

    QMap<int, BaseFigureItem*> m_figures;

    // Элементы таблицы
    QTableView* m_tableView = nullptr;
    QSqlTableModel* m_tableModel = nullptr;
    FigureCountDelegate* m_countDelegate = nullptr;

    // Элементы фильтрации
    QLineEdit* m_filterIdEdit = nullptr;
    QComboBox* m_filterTypeCombo = nullptr;
    QSpinBox* m_filterCountSpin = nullptr;
    QPushButton* m_applyFilterBtn = nullptr;
    QPushButton* m_deleteBtn = nullptr;
};