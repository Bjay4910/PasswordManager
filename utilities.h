/********************************************************************
 * utilities.h  (Header only)
 * Purpose: Small helpers used across the app (validation, formatting,
 *          clipboard helpers, etc.).
 *
 * NOTE: Declarations only. Implement in utilities.cpp.
 ********************************************************************/

// TODO 1: Add header guard (#ifndef UTILITIES_H ... #define ... #endif)

// TODO 2: Include minimal Qt headers you need for declarations:
//         - Include <QString> since it appears in function prototypes.

// TODO 3: Declare a namespace Utilities with prototypes ONLY (no bodies):
//   namespace Utilities {
//     // Returns true if s is empty or all whitespace.
//     bool isBlank(const QString& s);
//
//     // Returns a trimmed, lower-cased copy of s.
//     QString trimLower(const QString& s);
//
//     // Very basic password strength check (length + diversity).
//     bool isStrongPassword(const QString& pwd);
//
//     // Copy text to clipboard (use QGuiApplication/QClipboard).
//     void copyToClipboard(const QString& text);
//   }

// TODO 4: Leave implementation to utilities.cpp.
#ifndef UTILITIES_H
#define UTILITIES_H
#include <QString>  

namespace Utilities {
    // Returns true if s is empty or all whitespace.
    bool isBlank(const QString& s);

    // Returns a trimmed, lower-cased copy of s.
    QString trimLower(const QString& s);

    // Very basic password strength check (length + diversity).
    bool isStrongPassword(const QString& pwd);

    // Copy text to clipboard (use QGuiApplication/QClipboard).
    void copyToClipboard(const QString& text);
}
#endif // UTILITIES_H