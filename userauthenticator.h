/********************************************************************
 * userauthenticator.h  (Header only)
 * Purpose: High-level user login/registration using DatabaseManager.
 *
 * NOTE: Declarations only. Implement in userauthenticator.cpp.
 ********************************************************************/

// TODO 1: Add header guard

// TODO 2: Forward declare classes you use if possible:
//         class DatabaseManager;
//         class QString;

// TODO 3: Declare class UserAuthenticator
//   public:
//     // ctor that receives a DatabaseManager reference (or pointer)
//     // dtor (default ok)
//     // bool registerUser(const QString& username, const QString& password)
//     // bool login(const QString& username, const QString& password)
//     // Optional: bool userExists(const QString& username) const
//   private:
//     // DatabaseManager& db_ (or pointer) – do NOT own it
//     // Helper: QString generateSalt() const
//     // Helper: QString hashPassword(const QString& password,
//     //                              const QString& salt) const

#ifndef USERAUTHENTICATOR_H
#define USERAUTHENTICATOR_H 
#include <QString>

class DatabaseManager;
class UserAuthenticator {
public:
    UserAuthenticator(DatabaseManager& db);
    ~UserAuthenticator() = default;
    bool registerUser(const QString& username, const QString& password);
    bool login(const QString& username, const QString& password);
    bool userExists(const QString& username) const;     
private:
    DatabaseManager& db_; // do NOT own it
    QString generateSalt() const;
    QString hashPassword(const QString& password, const QString& salt) const;
};
#endif // USERAUTHENTICATOR_H