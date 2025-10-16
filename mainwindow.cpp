/********************************************************************
 * mainwindow.cpp
 * Purpose: Wire UI (mainwindow.ui) to DB + Auth logic.
 ********************************************************************/

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"
#include "userauthenticator.h"
#include "credential.h"
#include "utilities.h"

#include <QMessageBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QLineEdit>
#include <QHeaderView>

// ===== ctor/dtor ===================================================

MainWindow::MainWindow(DatabaseManager& db, UserAuthenticator& auth, QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), db_(db), auth_(auth)
{
    ui->setupUi(this);

    // Apply VS Code dark theme stylesheet
    this->setStyleSheet(R"(
        QMainWindow {
            background-color: #1e1e1e;
        }

        QWidget {
            font-family: "Segoe UI", "SF Pro Display", -apple-system, BlinkMacSystemFont, sans-serif;
            color: #cccccc;
        }

        QLabel#lblTitle {
            color: #ffffff;
            font-size: 28px;
            font-weight: 600;
            padding: 20px;
            background-color: transparent;
        }

        QLabel {
            color: #cccccc;
            background-color: transparent;
        }

        QGroupBox {
            background-color: #252526;
            border: 1px solid #3e3e42;
            border-radius: 8px;
            margin-top: 15px;
            padding: 20px;
            font-size: 14px;
            font-weight: 600;
            color: #ffffff;
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            padding: 5px 10px;
            color: #ffffff;
            background-color: transparent;
        }

        QLineEdit {
            background-color: #3c3c3c;
            border: 1px solid #3e3e42;
            border-radius: 4px;
            padding: 8px 12px;
            font-size: 14px;
            color: #cccccc;
            selection-background-color: #264f78;
        }

        QLineEdit:focus {
            border: 1px solid #007acc;
            background-color: #3c3c3c;
        }

        QPushButton {
            background-color: #0e639c;
            color: #ffffff;
            border: none;
            border-radius: 4px;
            padding: 10px 20px;
            font-size: 14px;
            font-weight: 500;
            min-width: 100px;
        }

        QPushButton:hover {
            background-color: #1177bb;
        }

        QPushButton:pressed {
            background-color: #0d5a8f;
        }

        QPushButton#btnDelete {
            background-color: #c72e0f;
        }

        QPushButton#btnDelete:hover {
            background-color: #e03e12;
        }

        QPushButton#btnDelete:pressed {
            background-color: #a82a0c;
        }

        QPushButton#btnCopy {
            background-color: #0e7a0d;
        }

        QPushButton#btnCopy:hover {
            background-color: #0f8c0d;
        }

        QPushButton#btnCopy:pressed {
            background-color: #0a650a;
        }

        QPushButton#btnRefresh {
            background-color: #5a5a5a;
        }

        QPushButton#btnRefresh:hover {
            background-color: #6e6e6e;
        }

        QPushButton#btnUpdate {
            background-color: #6d4c9f;
        }

        QPushButton#btnUpdate:hover {
            background-color: #7e5db0;
        }

        QTableWidget {
            background-color: #1e1e1e;
            alternate-background-color: #252526;
            border: 1px solid #3e3e42;
            border-radius: 4px;
            gridline-color: #3e3e42;
            font-size: 13px;
            color: #cccccc;
        }

        QTableWidget::item {
            padding: 8px;
            border: none;
        }

        QTableWidget::item:selected {
            background-color: #264f78;
            color: #ffffff;
        }

        QTableWidget::item:hover {
            background-color: #2a2d2e;
        }

        QHeaderView::section {
            background-color: #252526;
            color: #ffffff;
            padding: 10px;
            border: none;
            border-bottom: 1px solid #3e3e42;
            border-right: 1px solid #3e3e42;
            font-weight: 600;
            font-size: 13px;
        }

        QHeaderView::section:last {
            border-right: none;
        }

        QMenuBar {
            background-color: #3c3c3c;
            color: #cccccc;
            border-bottom: 1px solid #3e3e42;
            padding: 4px;
        }

        QMenuBar::item {
            background-color: transparent;
            padding: 6px 12px;
            border-radius: 4px;
        }

        QMenuBar::item:selected {
            background-color: #264f78;
            color: #ffffff;
        }

        QMenu {
            background-color: #252526;
            border: 1px solid #3e3e42;
            color: #cccccc;
        }

        QMenu::item:selected {
            background-color: #264f78;
            color: #ffffff;
        }

        QStatusBar {
            background-color: #007acc;
            color: #ffffff;
            font-size: 12px;
        }
    )");

    // Adjust column sizing
    ui->tableCredentials->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Connect buttons to their slots
    initUiConnections();

    // Load data into table
    loadTable();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ===== helpers =====================================================

void MainWindow::initUiConnections()
{
    connect(ui->btnAdd,    &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(ui->btnUpdate, &QPushButton::clicked, this, &MainWindow::onUpdateClicked);
    connect(ui->btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
    connect(ui->btnRefresh,&QPushButton::clicked, this, &MainWindow::onRefreshClicked);
    connect(ui->btnCopy,   &QPushButton::clicked, this, &MainWindow::onCopyPassClicked);

    connect(ui->tableCredentials, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::onSelectionChanged);
}

void MainWindow::loadTable()
{
    ui->tableCredentials->clearContents();
    auto credentials = db_.getAllCredentials();
    ui->tableCredentials->setRowCount(credentials.size());

    for (int i = 0; i < credentials.size(); ++i) {
        ui->tableCredentials->setItem(i, 0, new QTableWidgetItem(credentials[i].getSite()));
        ui->tableCredentials->setItem(i, 1, new QTableWidgetItem(credentials[i].getUsername()));
        ui->tableCredentials->setItem(i, 2, new QTableWidgetItem(credentials[i].getPassword()));
    }
}

bool MainWindow::validateInputs() const
{
    return !(ui->editSite->text().trimmed().isEmpty() ||
             ui->editUser->text().trimmed().isEmpty() ||
             ui->editPass->text().isEmpty());
}

Credential MainWindow::currentInput() const
{
    return Credential(ui->editSite->text(),
                      ui->editUser->text(),
                      ui->editPass->text());
}

void MainWindow::clearInputs()
{
    ui->editSite->clear();
    ui->editUser->clear();
    ui->editPass->clear();
}

void MainWindow::fillInputsFromRow(int row)
{
    ui->editSite->setText(ui->tableCredentials->item(row, 0)->text());
    ui->editUser->setText(ui->tableCredentials->item(row, 1)->text());
    ui->editPass->setText(ui->tableCredentials->item(row, 2)->text());
}

// ===== slots =======================================================

void MainWindow::onAddClicked()
{
    if (!validateInputs()) {
        QMessageBox::warning(this, "Invalid Input", "Please fill all fields.");
        return;
    }

    Credential c = currentInput();
    if (!db_.addCredential(c)) {
        QMessageBox::critical(this, "Error", "Failed to add credential.");
        return;
    }

    clearInputs();
    loadTable();
}

void MainWindow::onUpdateClicked()
{
    int row = ui->tableCredentials->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No Selection", "Select a credential to update.");
        return;
    }

    Credential oldC(
        ui->tableCredentials->item(row, 0)->text(),
        ui->tableCredentials->item(row, 1)->text(),
        ui->tableCredentials->item(row, 2)->text());

    Credential newC = currentInput();
    if (!db_.updateCredential(oldC, newC)) {
        QMessageBox::critical(this, "Error", "Failed to update credential.");
        return;
    }

    loadTable();
}

void MainWindow::onDeleteClicked()
{
    int row = ui->tableCredentials->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No Selection", "Select a credential to delete.");
        return;
    }

    QString site = ui->tableCredentials->item(row, 0)->text();
    QString user = ui->tableCredentials->item(row, 1)->text();

    if (!db_.deleteCredential(site, user)) {
        QMessageBox::critical(this, "Error", "Failed to delete credential.");
        return;
    }

    loadTable();
}

void MainWindow::onRefreshClicked()
{
    loadTable();
}

void MainWindow::onCopyPassClicked()
{
    int row = ui->tableCredentials->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No Selection", "Select a credential to copy.");
        return;
    }

    QString pass = ui->tableCredentials->item(row, 2)->text();
    Utilities::copyToClipboard(pass);
    QMessageBox::information(this, "Copied", "Password copied to clipboard.");
}

void MainWindow::onSelectionChanged()
{
    int row = ui->tableCredentials->currentRow();
    if (row >= 0)
        fillInputsFromRow(row);
}
