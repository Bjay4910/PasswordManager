#include "databasemanager.h"

#include <QDebug>
#include <QVariant>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>

static const char* kConnName = "app";

DatabaseManager::DatabaseManager()
{
    // connection gets created in open()
}

DatabaseManager::~DatabaseManager()
{
    close();
    if (QSqlDatabase::contains(kConnName)) {
        db_ = QSqlDatabase();
        QSqlDatabase::removeDatabase(kConnName);
    }
}

// driver: "QSQLITE" or "QODBC"
// connectionStr: file path for SQLite, DSN string for ODBC
bool DatabaseManager::open(const QString& driver, const QString& connectionStr)
{
    close();
    if (QSqlDatabase::contains(kConnName)) {
        QSqlDatabase::removeDatabase(kConnName);
    }

    db_ = QSqlDatabase::addDatabase(driver, kConnName);

    if (driver.compare("QSQLITE", Qt::CaseInsensitive) == 0) {
        db_.setDatabaseName(connectionStr);
    } else if (driver.compare("QODBC", Qt::CaseInsensitive) == 0) {
        db_.setDatabaseName(connectionStr);
    } else {
        qDebug() << "Unsupported driver:" << driver;
        return false;
    }

    if (!db_.open()) {
        qDebug() << "Failed to open database:" << db_.lastError().text();
        return false;
    }
    return true;
}

void DatabaseManager::close()
{
    if (db_.isValid() && db_.isOpen()) {
        db_.close();
    }
}

bool DatabaseManager::ensureSchema()
{
    if (!db_.isOpen()) {
        qDebug() << "Database not open in ensureSchema";
        return false;
    }

    QSqlQuery query(db_);

    const QString createUsersTable = R"(
        CREATE TABLE IF NOT EXISTS USERS (
            username TEXT PRIMARY KEY,
            passHash TEXT NOT NULL,
            salt     TEXT NOT NULL
        )
    )";
    if (!executeQuery(query, createUsersTable)) {
        return false;
    }

    const QString createCredentialsTable = R"(
        CREATE TABLE IF NOT EXISTS CREDENTIALS (
            site     TEXT NOT NULL,
            username TEXT NOT NULL,
            password TEXT NOT NULL,
            PRIMARY KEY (site, username)
        )
    )";
    if (!executeQuery(query, createCredentialsTable)) {
        return false;
    }

    return true;
}

bool DatabaseManager::addCredential(const Credential& credential)
{
    if (!db_.isOpen()) {
        qDebug() << "Database not open in addCredential";
        return false;
    }

    QSqlQuery query(db_);
    const QString sql = R"(
        INSERT INTO CREDENTIALS (site, username, password)
        VALUES (?, ?, ?)
    )";

    const QVariantList params {
        credential.getSite(),
        credential.getUsername(),
        credential.getPassword()
    };

    return executeQuery(query, sql, params);
}

bool DatabaseManager::updateCredential(const Credential& oldC, const Credential& newC)
{
    if (!db_.isOpen()) {
        qDebug() << "Database not open in updateCredential";
        return false;
    }

    QSqlQuery query(db_);
    const QString sql = R"(
        UPDATE CREDENTIALS
           SET site = ?, username = ?, password = ?
         WHERE site = ? AND username = ?
    )";

    const QVariantList params {
        newC.getSite(), newC.getUsername(), newC.getPassword(),
        oldC.getSite(), oldC.getUsername()
    };

    return executeQuery(query, sql, params);
}

bool DatabaseManager::deleteCredential(const QString& site, const QString& username)
{
    if (!db_.isOpen()) {
        qDebug() << "Database not open in deleteCredential";
        return false;
    }

    QSqlQuery query(db_);
    const QString sql = R"(
        DELETE FROM CREDENTIALS WHERE site = ? AND username = ?
    )";

    const QVariantList params { site, username };
    return executeQuery(query, sql, params);
}

QList<Credential> DatabaseManager::getAllCredentials() const
{
    QList<Credential> out;

    if (!db_.isOpen()) {
        qDebug() << "Database not open in getAllCredentials";
        return out;
    }

    QSqlQuery query(db_);
    const QString sql = R"(SELECT site, username, password FROM CREDENTIALS)";

    if (!executeQuery(query, sql)) {
        return out;
    }

    while (query.next()) {
        const QString site     = query.value(0).toString();
        const QString username = query.value(1).toString();
        const QString password = query.value(2).toString();
        out.append(Credential(site, username, password));
    }

    return out;
}

bool DatabaseManager::createUser(const QString& username,
                                 const QString& passHash,
                                 const QString& salt)
{
    if (!db_.isOpen()) {
        qDebug() << "Database not open in createUser";
        return false;
    }

    QSqlQuery query(db_);
    const QString sql = R"(
        INSERT INTO USERS (username, passHash, salt)
        VALUES (?, ?, ?)
    )";

    const QVariantList params { username, passHash, salt };
    return executeQuery(query, sql, params);
}

bool DatabaseManager::fetchUserHashSalt(const QString& username,
                                        QString& outHash,
                                        QString& outSalt) const
{
    if (!db_.isOpen()) {
        qDebug() << "Database not open in fetchUserHashSalt";
        return false;
    }

    QSqlQuery query(db_);
    const QString sql = R"(
        SELECT passHash, salt FROM USERS WHERE username = ?
    )";

    const QVariantList params { username };
    if (!executeQuery(query, sql, params)) {
        return false;
    }

    if (!query.next()) {
        return false;
    }

    outHash = query.value(0).toString();
    outSalt = query.value(1).toString();
    return true;
}

bool DatabaseManager::executeQuery(QSqlQuery& query,
                                   const QString& sql,
                                   const QVariantList& params) const
{
    if (!query.prepare(sql)) {
        qDebug() << "Failed to prepare query:" << query.lastError().text();
        return false;
    }

    for (int i = 0; i < params.size(); ++i) {
        query.bindValue(i, params[i]);
    }

    if (!query.exec()) {
        qDebug() << "Failed to execute query:" << query.lastError().text();
        return false;
    }
    return true;
}
