/********************************************************************
 * mainwindow.h
 * Purpose: Declare the MainWindow class and its UI connections.
 ********************************************************************/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "databasemanager.h"
#include "userauthenticator.h"
#include "credential.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(DatabaseManager& db, UserAuthenticator& auth, QWidget* parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow* ui;
    DatabaseManager& db_;
    UserAuthenticator& auth_;

    // ===== Helper functions =====
    void initUiConnections();
    void loadTable();
    bool validateInputs() const;
    Credential currentInput() const;
    void clearInputs();
    void fillInputsFromRow(int row);

private slots:
    void onAddClicked();
    void onUpdateClicked();
    void onDeleteClicked();
    void onRefreshClicked();
    void onCopyPassClicked();
    void onSelectionChanged();
};

#endif // MAINWINDOW_H