/********************************************************************
 * main.cpp
 * Purpose: Application entry point; initialize Qt app, DB, and GUI.
 ********************************************************************/

#include <QApplication>
#include "mainwindow.h"
#include "databasemanager.h"
#include "userauthenticator.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Create and open database
    DatabaseManager db;
    db.open("QSQLITE", "password_manager.db");
    db.ensureSchema();

    // Create authenticator
    UserAuthenticator auth(db);

    // Create and show main window
    MainWindow window(db, auth);
    window.show();

    return app.exec();
}
