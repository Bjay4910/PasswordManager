// credential.h
// Simple credential storage class for site/username/password combos

#ifndef CREDENTIAL_H
#define CREDENTIAL_H

#include <QString>  

class Credential {
public:
    Credential();
    Credential(const QString &site, const QString &username, const QString &password);

    QString getSite() const;
    QString getUsername() const;
    QString getPassword() const;

    void setSite(const QString &site);
    void setUsername(const QString &username);
    void setPassword(const QString &password);

private:
    QString site;
    QString username;
    QString password;
};

#endif // CREDENTIAL_H
