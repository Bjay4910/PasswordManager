/********************************************************************
 * credential.cpp
 * Purpose: Implement the Credential class declared in credential.h
 ********************************************************************/

// TODO 1: #include "credential.h"

// TODO 2: Implement default constructor
//   - Initialize site/username/password to empty strings

// TODO 3: Implement parameterized constructor
//   - Initialize members from parameters

// TODO 4: Implement getters (const) for site, username, password

// TODO 5: Implement setters for site, username, password

#include "credential.h"
#include <QString>

// Implement default constructor
Credential::Credential() : site(""), username(""), password("") {}

// Implement parameterized constructor
Credential::Credential(const QString &site, const QString &username, const QString &password)
    : site(site), username(username), password(password) {}

// Implement getters
QString Credential::getSite() const {
    return site;
}   

QString Credential::getUsername() const {
    return username;
}

QString Credential::getPassword() const {
    return password;
}

// Implement setters
void Credential::setSite(const QString &site) {
    this->site = site;
}

void Credential::setUsername(const QString &username) {
    this->username = username;
}   

void Credential::setPassword(const QString &password) {
    this->password = password;
}




