#include "userauthenticator.h"
#include "databasemanager.h"
#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QByteArray>
#include <QDebug>

// ctor
UserAuthenticator::UserAuthenticator(DatabaseManager& db) : db_(db) {}

// registerUser
bool UserAuthenticator::registerUser(const QString& username, const QString& password) {
    if (username.trimmed().isEmpty() || password.isEmpty()) return false;
    if (userExists(username)) return false;

    const QString salt = generateSalt();
    const QString passHash = hashPassword(password, salt);
    return db_.createUser(username, passHash, salt);
}

// login
bool UserAuthenticator::login(const QString& username, const QString& password) {
    if (username.trimmed().isEmpty() || password.isEmpty()) return false;

    QString storedHash, storedSalt;
    if (!db_.fetchUserHashSalt(username, storedHash, storedSalt)) return false;

    const QString computedHash = hashPassword(password, storedSalt);
    return computedHash == storedHash; // or constantTimeEqual(...) from above
}

// userExists
bool UserAuthenticator::userExists(const QString& username) const {
    QString h, s;
    return db_.fetchUserHashSalt(username, h, s);
}

// generateSalt
QString UserAuthenticator::generateSalt() const {
    constexpr int saltLen = 16;
    QByteArray salt(saltLen, Qt::Uninitialized);
    for (int i = 0; i < saltLen; ++i)
        salt[i] = static_cast<char>(QRandomGenerator::global()->generate() & 0xFF);
    return QString::fromLatin1(salt.toBase64());
}

// hashPassword
QString UserAuthenticator::hashPassword(const QString& password, const QString& salt) const {
    const QByteArray combined = salt.toUtf8() + password.toUtf8();
    const QByteArray hash = QCryptographicHash::hash(combined, QCryptographicHash::Sha256);
    return QString::fromLatin1(hash.toHex());
}
