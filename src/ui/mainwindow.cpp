#include "mainwindow.h"
#include "graphics/rectitem.h"
#include "graphics/ellipseitem.h"
#include "graphics/polygonitem.h"
#include "graphics/connectionitem.h"
#include "graphics/figurecountdelegate.h"
#include "database/databasemanager.h"

#include <random>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <QHeaderView>
#include <QLabel>
#include <QItemSelectionModel>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Rostel Task - Графическая сцена");
    resize(1200, 800);

    QWidget* centralWidget = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    setCentralWidget(centralWidget);

    m_scene = new QGraphicsScene(this);
    m_scene->setSceneRect(0, 0, 2000, 2000);

    m_view = new QGraphicsView(m_scene, this);
    m_view->setRenderHint(QPainter::Antialiasing);
    m_view->setMinimumWidth(700);
    mainLayout->addWidget(m_view, 3);

    QWidget* rightPanel = new QWidget(this);
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);

    setupFilters(rightLayout);
    setupTableView(rightLayout);

    mainLayout->addWidget(rightPanel, 1);

    connect(m_scene, &QGraphicsScene::selectionChanged, this, &MainWindow::onSelectionChanged);

    QToolBar* toolbar = addToolBar("Фигуры");

    QAction* actRect = toolbar->addAction("Добавить Прямоугольник");
    QAction* actEllipse = toolbar->addAction("Добавить Эллипс");
    QAction* actPolygon = toolbar->addAction("Добавить Многоугольник");
    QAction* actConnection = toolbar->addAction("Режим связи");
    actConnection->setCheckable(true);

    connect(actConnection, &QAction::toggled, this, &MainWindow::toggleConnectionMode);
    connect(actRect, &QAction::triggered, this, &MainWindow::addRect);
    connect(actEllipse, &QAction::triggered, this, &MainWindow::addEllipse);
    connect(actPolygon, &QAction::triggered, this, &MainWindow::addPolygon);

    loadFiguresFromDb();
    loadConnectionsFromDb();
    updateAllTypeCounts();
    m_tableModel->select();
}

int MainWindow::getRandomInt(int min, int max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(min, max);
    return distrib(gen);
}

void MainWindow::addRect()
{
    qreal x = getRandomInt(0, 800);
    qreal y = getRandomInt(0, 600);
    qreal w = 100, h = 80;

    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare("INSERT INTO figures (type, width, height, pos_x, pos_y, type_count) "
              "VALUES (:type, :w, :h, :x, :y, 1)");
    q.bindValue(":type", BaseFigureItem::TypeRect);
    q.bindValue(":w", w);
    q.bindValue(":h", h);
    q.bindValue(":x", x);
    q.bindValue(":y", y);

    if (q.exec()) {
        int newId = q.lastInsertId().toInt();
        addFigureToScene(newId, BaseFigureItem::TypeRect, x, y, w, h);
        updateTypeCount(BaseFigureItem::TypeRect);
        m_tableModel->select();
    } else {
        qWarning() << "Ошибка добавления прямоугольника:" << q.lastError().text();
    }
}

void MainWindow::addEllipse()
{
    qreal x = getRandomInt(0, 800);
    qreal y = getRandomInt(0, 600);
    qreal w = 120, h = 100;

    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare("INSERT INTO figures (type, width, height, pos_x, pos_y, type_count) "
              "VALUES (:type, :w, :h, :x, :y, 1)");
    q.bindValue(":type", BaseFigureItem::TypeEllipse);
    q.bindValue(":w", w);
    q.bindValue(":h", h);
    q.bindValue(":x", x);
    q.bindValue(":y", y);

    if (q.exec()) {
        int newId = q.lastInsertId().toInt();
        addFigureToScene(newId, BaseFigureItem::TypeEllipse, x, y, w, h);
        updateTypeCount(BaseFigureItem::TypeEllipse);
        m_tableModel->select();
    }
}

void MainWindow::addPolygon()
{
    qreal x = getRandomInt(0, 800);
    qreal y = getRandomInt(0, 600);
    qreal w = 100, h = 100;

    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare("INSERT INTO figures (type, width, height, pos_x, pos_y, type_count) "
              "VALUES (:type, :w, :h, :x, :y, 1)");
    q.bindValue(":type", BaseFigureItem::TypePolygon);
    q.bindValue(":w", w);
    q.bindValue(":h", h);
    q.bindValue(":x", x);
    q.bindValue(":y", y);

    if (q.exec()) {
        int newId = q.lastInsertId().toInt();
        addFigureToScene(newId, BaseFigureItem::TypePolygon, x, y, w, h);
        updateTypeCount(BaseFigureItem::TypePolygon);
        m_tableModel->select();
    }
}

void MainWindow::addFigureToScene(int id, int type, qreal x, qreal y, qreal w, qreal h)
{
    BaseFigureItem* item = nullptr;

    switch (type) {
    case BaseFigureItem::TypeRect:
        item = new RectItem(id, w, h);
        break;
    case BaseFigureItem::TypeEllipse:
        item = new EllipseItem(id, w, h);
        break;
    case BaseFigureItem::TypePolygon:
        item = new PolygonItem(id, w, h);
        break;
    }

    if (item) {
        item->setPos(x, y);
        m_scene->addItem(item);
        m_figures[id] = item;
    }
}

void MainWindow::loadFiguresFromDb()
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.exec("SELECT id, type, width, height, pos_x, pos_y FROM figures");

    while (q.next()) {
        int id = q.value("id").toInt();
        int type = q.value("type").toInt();
        qreal w = q.value("width").toReal();
        qreal h = q.value("height").toReal();
        qreal x = q.value("pos_x").toReal();
        qreal y = q.value("pos_y").toReal();

        addFigureToScene(id, type, x, y, w, h);
    }
}

void MainWindow::loadConnectionsFromDb()
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.exec("SELECT source_id, target_id FROM connections");

    while (q.next()) {
        int sourceId = q.value("source_id").toInt();
        int targetId = q.value("target_id").toInt();

        if (m_figures.contains(sourceId) && m_figures.contains(targetId)) {
            createConnection(m_figures[sourceId], m_figures[targetId]);
        } else {
            qWarning() << "Не найдены фигуры для связи:" << sourceId << "->" << targetId;
        }
    }
}

void MainWindow::toggleConnectionMode(bool checked)
{
    m_connectionMode = checked;
    m_scene->clearSelection();
    m_selectedFigure = nullptr;

    if (checked) {
        statusBar()->showMessage("Режим связи: Выберите первую фигуру, затем вторую", 3000);
    } else {
        statusBar()->showMessage("Обычный режим", 3000);
    }
}

void MainWindow::onSelectionChanged()
{
    if (!m_connectionMode) return;

    auto selected = m_scene->selectedItems();
    if (selected.isEmpty()) {
        m_selectedFigure = nullptr;
        return;
    }

    BaseFigureItem* clickedFigure = dynamic_cast<BaseFigureItem*>(selected.first());
    if (!clickedFigure) return;

    if (!m_selectedFigure) {
        m_selectedFigure = clickedFigure;
        statusBar()->showMessage("Первая фигура выбрана. Теперь выберите вторую для связи.", 3000);
    } else {
        if (m_selectedFigure != clickedFigure) {
            createConnection(m_selectedFigure, clickedFigure);
        } else {
            QMessageBox::information(this, "Внимание", "Нельзя связать фигуру саму с собой.");
        }

        m_scene->clearSelection();
        m_selectedFigure = nullptr;
        statusBar()->showMessage("Связь создана. Выберите следующую пару или отключите режим.", 3000);
    }
}

void MainWindow::createConnection(BaseFigureItem* source, BaseFigureItem* target)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare("INSERT INTO connections (source_id, target_id) VALUES (:src, :tgt)");
    q.bindValue(":src", source->id());
    q.bindValue(":tgt", target->id());

    if (q.exec()) {
        ConnectionItem* conn = new ConnectionItem(source, target);
        m_scene->addItem(conn);

        source->addConnection(conn);
        target->addConnection(conn);
    } else {
        if (q.lastError().text().contains("UNIQUE constraint failed")) {
            QMessageBox::information(this, "Информация", "Такая связь уже существует.");
        } else {
            QMessageBox::warning(this, "Ошибка БД", "Не удалось создать связь: " + q.lastError().text());
        }
    }
}

void MainWindow::setupFilters(QVBoxLayout* layout)
{
    QLabel* title = new QLabel("<b>Фильтры и управление</b>");
    layout->addWidget(title);

    QHBoxLayout* idLayout = new QHBoxLayout();
    idLayout->addWidget(new QLabel("ID:"));
    m_filterIdEdit = new QLineEdit();
    m_filterIdEdit->setPlaceholderText("1, 5, 10");
    idLayout->addWidget(m_filterIdEdit);
    layout->addLayout(idLayout);

    QHBoxLayout* typeLayout = new QHBoxLayout();
    typeLayout->addWidget(new QLabel("Тип:"));
    m_filterTypeCombo = new QComboBox();
    m_filterTypeCombo->addItem("Все", -1);
    m_filterTypeCombo->addItem("Прямоугольник", BaseFigureItem::TypeRect);
    m_filterTypeCombo->addItem("Эллипс", BaseFigureItem::TypeEllipse);
    m_filterTypeCombo->addItem("Многоугольник", BaseFigureItem::TypePolygon);
    typeLayout->addWidget(m_filterTypeCombo);
    layout->addLayout(typeLayout);

    QHBoxLayout* countLayout = new QHBoxLayout();
    countLayout->addWidget(new QLabel("Кол-во:"));
    m_filterCountSpin = new QSpinBox();
    m_filterCountSpin->setRange(0, 1000);
    m_filterCountSpin->setSpecialValueText("Все");
    countLayout->addWidget(m_filterCountSpin);
    layout->addLayout(countLayout);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    m_applyFilterBtn = new QPushButton("Применить фильтр");
    m_deleteBtn = new QPushButton("Удалить");
    m_deleteBtn->setEnabled(false);
    QPushButton* clearBtn = new QPushButton("Очистить БД");

    btnLayout->addWidget(m_applyFilterBtn);
    btnLayout->addWidget(m_deleteBtn);
    btnLayout->addWidget(clearBtn);
    layout->addLayout(btnLayout);

    connect(m_applyFilterBtn, &QPushButton::clicked, this, &MainWindow::applyFilters);
    connect(m_deleteBtn, &QPushButton::clicked, this, &MainWindow::deleteSelectedFigure);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearDatabase);
}

void MainWindow::setupTableView(QVBoxLayout* layout)
{
    m_tableView = new QTableView(this);
    m_tableModel = new QSqlTableModel(this, DatabaseManager::instance().database());
    m_tableModel->setTable("figures");
    m_tableModel->setEditStrategy(QSqlTableModel::OnManualSubmit);

    m_tableModel->setHeaderData(0, Qt::Horizontal, "ID");
    m_tableModel->setHeaderData(1, Qt::Horizontal, "Тип");
    m_tableModel->setHeaderData(2, Qt::Horizontal, "Ширина");
    m_tableModel->setHeaderData(3, Qt::Horizontal, "Высота");
    m_tableModel->setHeaderData(4, Qt::Horizontal, "X");
    m_tableModel->setHeaderData(5, Qt::Horizontal, "Y");
    m_tableModel->setHeaderData(6, Qt::Horizontal, "Кол-во типа");

    m_tableView->setModel(m_tableModel);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->horizontalHeader()->setStretchLastSection(true);

    m_countDelegate = new FigureCountDelegate(this);
    m_tableView->setItemDelegateForColumn(6, m_countDelegate);

    layout->addWidget(m_tableView, 1);

    connect(m_tableView, &QTableView::doubleClicked, this, &MainWindow::onTableDoubleClicked);
    connect(m_tableView->selectionModel(), &QItemSelectionModel::selectionChanged,
            [this](const QItemSelection& selected, const QItemSelection&) {
                m_deleteBtn->setEnabled(!selected.isEmpty());
            });
}

void MainWindow::applyFilters()
{
    QString filter;

    QString idText = m_filterIdEdit->text().trimmed();
    if (!idText.isEmpty()) {
        QStringList ids = idText.split(",", Qt::SkipEmptyParts);
        QStringList idConditions;
        for (const QString& id : ids) {
            bool ok;
            int idVal = id.trimmed().toInt(&ok);
            if (ok) {
                idConditions << QString("id = %1").arg(idVal);
            }
        }
        if (!idConditions.isEmpty()) {
            filter += "(" + idConditions.join(" OR ") + ")";
        }
    }

    int typeValue = m_filterTypeCombo->currentData().toInt();
    if (typeValue >= 0) {
        if (!filter.isEmpty()) filter += " AND ";
        filter += QString("type = %1").arg(typeValue);
    }

    int countValue = m_filterCountSpin->value();
    if (countValue > 0) {
        if (!filter.isEmpty()) filter += " AND ";
        filter += QString("type_count = %1").arg(countValue);
    }

    m_tableModel->setFilter(filter);
    m_tableModel->select();
}

// ============================================================
// ИСПРАВЛЕННЫЙ МЕТОД: корректное удаление связей
// ============================================================
void MainWindow::deleteSelectedFigure()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) return;

    int row = selected.first().row();
    int id = m_tableModel->record(row).value("id").toInt();

    if (m_figures.contains(id)) {
        BaseFigureItem* item = m_figures[id];

        // Создаём копию списка, т.к. будем его модифицировать
        QList<ConnectionItem*> connections = item->connections();
        for (ConnectionItem* conn : connections) {
            // КРИТИЧЕСКИ ВАЖНО: удаляем связь из списков ДРУГИХ фигур
            // чтобы избежать висячих указателей и segfault
            BaseFigureItem* src = conn->sourceFigure();
            BaseFigureItem* tgt = conn->targetFigure();
            
            if (src && src != item) {
                src->removeConnection(conn);
            }
            if (tgt && tgt != item) {
                tgt->removeConnection(conn);
            }
            
            m_scene->removeItem(conn);
            delete conn;
        }

        m_scene->removeItem(item);
        delete item;
        m_figures.remove(id);
    }

    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare("DELETE FROM figures WHERE id = :id");
    q.bindValue(":id", id);

    if (q.exec()) {
        updateAllTypeCounts();
        m_tableModel->select();
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось удалить фигуру: " + q.lastError().text());
    }
}

void MainWindow::onTableDoubleClicked(const QModelIndex& index)
{
    int id = m_tableModel->record(index.row()).value("id").toInt();
    if (m_figures.contains(id)) {
        BaseFigureItem* item = m_figures[id];
        m_view->centerOn(item);
        m_scene->clearSelection();
        item->setSelected(true);
    }
}

void MainWindow::clearDatabase()
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Подтверждение",
        "Удалить ВСЕ фигуры и связи?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes) return;

    QSqlDatabase db = DatabaseManager::instance().database();
    db.transaction();

    QSqlQuery q(db);
    q.exec("DELETE FROM connections");
    q.exec("DELETE FROM figures");

    db.commit();

    m_scene->clear();
    m_figures.clear();
    m_selectedFigure = nullptr;

    m_tableModel->select();
}

void MainWindow::updateTypeCount(int type)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare("UPDATE figures SET type_count = "
              "(SELECT COUNT(*) FROM figures WHERE type = :t) "
              "WHERE type = :t");
    q.bindValue(":t", type);
    if (!q.exec()) {
        qWarning() << "Ошибка обновления type_count:" << q.lastError().text();
    }
}

void MainWindow::updateAllTypeCounts()
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.exec("UPDATE figures SET type_count = "
           "(SELECT COUNT(*) FROM figures AS f2 WHERE f2.type = figures.type)");
}