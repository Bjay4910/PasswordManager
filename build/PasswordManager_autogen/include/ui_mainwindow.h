/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionExit;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QLabel *lblTitle;
    QGroupBox *groupBoxInput;
    QFormLayout *formLayout;
    QLabel *lblSite;
    QLineEdit *editSite;
    QLabel *lblUser;
    QLineEdit *editUser;
    QLabel *lblPass;
    QLineEdit *editPass;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnAdd;
    QPushButton *btnUpdate;
    QPushButton *btnDelete;
    QPushButton *btnRefresh;
    QPushButton *btnCopy;
    QTableWidget *tableCredentials;
    QMenuBar *menubar;
    QMenu *menuFile;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        lblTitle = new QLabel(centralwidget);
        lblTitle->setObjectName("lblTitle");
        lblTitle->setAlignment(Qt::AlignCenter);
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        lblTitle->setFont(font);

        verticalLayout->addWidget(lblTitle);

        groupBoxInput = new QGroupBox(centralwidget);
        groupBoxInput->setObjectName("groupBoxInput");
        formLayout = new QFormLayout(groupBoxInput);
        formLayout->setObjectName("formLayout");
        lblSite = new QLabel(groupBoxInput);
        lblSite->setObjectName("lblSite");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, lblSite);

        editSite = new QLineEdit(groupBoxInput);
        editSite->setObjectName("editSite");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, editSite);

        lblUser = new QLabel(groupBoxInput);
        lblUser->setObjectName("lblUser");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, lblUser);

        editUser = new QLineEdit(groupBoxInput);
        editUser->setObjectName("editUser");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, editUser);

        lblPass = new QLabel(groupBoxInput);
        lblPass->setObjectName("lblPass");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, lblPass);

        editPass = new QLineEdit(groupBoxInput);
        editPass->setObjectName("editPass");
        editPass->setEchoMode(QLineEdit::Password);

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, editPass);


        verticalLayout->addWidget(groupBoxInput);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        btnAdd = new QPushButton(centralwidget);
        btnAdd->setObjectName("btnAdd");

        horizontalLayout->addWidget(btnAdd);

        btnUpdate = new QPushButton(centralwidget);
        btnUpdate->setObjectName("btnUpdate");

        horizontalLayout->addWidget(btnUpdate);

        btnDelete = new QPushButton(centralwidget);
        btnDelete->setObjectName("btnDelete");

        horizontalLayout->addWidget(btnDelete);

        btnRefresh = new QPushButton(centralwidget);
        btnRefresh->setObjectName("btnRefresh");

        horizontalLayout->addWidget(btnRefresh);

        btnCopy = new QPushButton(centralwidget);
        btnCopy->setObjectName("btnCopy");

        horizontalLayout->addWidget(btnCopy);


        verticalLayout->addLayout(horizontalLayout);

        tableCredentials = new QTableWidget(centralwidget);
        if (tableCredentials->columnCount() < 3)
            tableCredentials->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableCredentials->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableCredentials->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableCredentials->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        tableCredentials->setObjectName("tableCredentials");
        tableCredentials->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableCredentials->setSelectionMode(QAbstractItemView::SingleSelection);
        tableCredentials->horizontalHeader()->setStretchLastSection(true);

        verticalLayout->addWidget(tableCredentials);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuFile->menuAction());
        menuFile->addAction(actionExit);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Password Manager", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        lblTitle->setText(QCoreApplication::translate("MainWindow", "Password Manager", nullptr));
        groupBoxInput->setTitle(QCoreApplication::translate("MainWindow", "Credential Information", nullptr));
        lblSite->setText(QCoreApplication::translate("MainWindow", "Site:", nullptr));
        editSite->setPlaceholderText(QCoreApplication::translate("MainWindow", "e.g., google.com", nullptr));
        lblUser->setText(QCoreApplication::translate("MainWindow", "Username:", nullptr));
        editUser->setPlaceholderText(QCoreApplication::translate("MainWindow", "e.g., user@example.com", nullptr));
        lblPass->setText(QCoreApplication::translate("MainWindow", "Password:", nullptr));
        editPass->setPlaceholderText(QCoreApplication::translate("MainWindow", "Enter password", nullptr));
        btnAdd->setText(QCoreApplication::translate("MainWindow", "Add", nullptr));
        btnUpdate->setText(QCoreApplication::translate("MainWindow", "Update", nullptr));
        btnDelete->setText(QCoreApplication::translate("MainWindow", "Delete", nullptr));
        btnRefresh->setText(QCoreApplication::translate("MainWindow", "Refresh", nullptr));
        btnCopy->setText(QCoreApplication::translate("MainWindow", "Copy Password", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableCredentials->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "Site", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableCredentials->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "Username", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableCredentials->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "Password", nullptr));
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
