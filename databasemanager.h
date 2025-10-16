/********************************************************************
 * databasemanager.h  (Header only)
 * Purpose: Manage persistence of users and credentials using Qt SQL.
 *
 * NOTE: Declarations only. Implement in databasemanager.cpp.
 ********************************************************************/

#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

// Qt
#include <QString>
#include <QList>
#include <QVariant>               // <-- needed for QVariant & QVariantList
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>

// App
#include "credential.h"

// Manages DB connection, schema, and CRUD.
class DatabaseManager {
public:
    // ctor/dtor
    DatabaseManager();
    ~DatabaseManager();

    // Open/close connection
    //   driver: "QSQLITE", "QODBC", etc.
    //   connectionStr: for SQLite: file path; for ODBC: DSN; etc.
    bool open(const QString& driver, const QString& connectionStr);
    void close();

    // Ensure tables exist
    bool ensureSchema();

    // Credential CRUD
    bool addCredential(const Credential& credential);
    bool updateCredential(const Credential& oldC, const Credential& newC);
    bool deleteCredential(const QString& site, const QString& username);
    QList<Credential> getAllCredentials() const;   

    // User auth support
    bool createUser(const QString& username, const QString& passHash, const QString& salt);
    bool fetchUserHashSalt(const QString& username, QString& outHash, QString& outSalt) const;

private:
    QSqlDatabase db_;

    // Helper to prepare/bind/exec queries
    bool executeQuery(QSqlQuery& query,
                      const QString& sql,
                      const QVariantList& params = {}) const;
};

#endif // DATABASEMANAGER_H
