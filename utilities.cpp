/********************************************************************
 * utilities.cpp
 * Purpose: Implement helper functions declared in utilities.h.
 ********************************************************************/

#include "utilities.h"
#include <QGuiApplication>
#include <QClipboard>
#include <QRegularExpression> // (optional; not used below, safe to remove if unused)

// Put implementations in the Utilities namespace
namespace Utilities {

// isBlank: true if empty or all whitespace
bool isBlank(const QString& s) {
    return s.trimmed().isEmpty();
}

// trimLower: trimmed + lower-cased
QString trimLower(const QString& s) {
    return s.trimmed().toLower();
}

// Very basic strength check: length >= 8 and at least 3 of 4 categories
bool isStrongPassword(const QString& pwd) {
    if (pwd.length() < 8) return false;

    bool hasUpper = false, hasLower = false, hasDigit = false, hasSymbol = false;

    for (const QChar& ch : pwd) {
        if (ch.isUpper())       hasUpper  = true;
        else if (ch.isLower())  hasLower  = true;
        else if (ch.isDigit())  hasDigit  = true;
        else if (!ch.isSpace()) hasSymbol = true; // count any non-space, non-alnum as symbol
    }

    const int categories = (hasUpper ? 1 : 0)
                         + (hasLower ? 1 : 0)
                         + (hasDigit ? 1 : 0)
                         + (hasSymbol ? 1 : 0);

    return categories >= 3;
}

// Copy text to system clipboard
void copyToClipboard(const QString& text) {
    if (QClipboard* cb = QGuiApplication::clipboard()) {
        cb->setText(text);
    }
}

} // namespace Utilities