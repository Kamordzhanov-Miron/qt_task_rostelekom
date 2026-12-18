#include <QApplication>
#include <QDebug>

#include "database/databasemanager.h"
#include "ui/mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("RostelTask");

    if (!DatabaseManager::instance().initialize()) {
        qCritical() << "Критическая ошибка инициализации БД. Выход.";
        return -1;
    }

    MainWindow window;
    window.show();

    return app.exec();
}