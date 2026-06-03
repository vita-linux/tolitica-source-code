// IMPLICIT CLASSES
#include "widget.h"
#include "./ui_widget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QPlainTextEdit>
#include <QFontDatabase>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QFile>
#include <QIODevice>

// OUR OWN CLASSES
#include "dockButton.h"
#include "hardenCard.h"
#include "homeCard.h"
#include "iconPanel.h"
#include "iconbutton.h"
#include "panelAnim.h"
#include "xrayBackupCard.h"
#include "gnrlBtn.h"
#include "toggleSwitch.h"
#include "just-test/flatpakChecker.h"

// FOR MEMBER VARIABLES
    // ** SUB-PAGES INSIDE PAGES ** //
#include "H_SP_gnrlSettings.h"
    // ** //
Widget::Widget(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    setWindowTitle("Tolitica");
    resize(1280, 720);
    setWindowIcon(QIcon(":/icons/resources/icons/logo_y2k.svg"));

    // ## Central Widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    // ## Central Widget

    // ## MainWidgetLayout and CentralStackedWidget
    QVBoxLayout *mainWidgetLayout = new QVBoxLayout(centralWidget);
    mainWidgetLayout->setContentsMargins(0, 0, 0, 0);
    QStackedWidget *stackedWidget = new QStackedWidget(this);
    stackedWidget->setCurrentIndex(0);
    mainWidgetLayout->addWidget(stackedWidget);

    // ## The main page and its layout
    QWidget *mainPage = new QWidget();
    stackedWidget->addWidget(mainPage);
    QVBoxLayout *mainPageLayout = new QVBoxLayout(mainPage);
    mainPageLayout->setContentsMargins(10, 10, 10, 10);
    mainPageLayout->setSpacing(6);

    // ==== Top bar ==== //
    QWidget *topBar = new QWidget(mainPage);
    QHBoxLayout *topBarLayout = new QHBoxLayout(topBar);
    topBarLayout->setContentsMargins(0, 0, 0, 0);
    topBarLayout->setSpacing(0);

    QPushButton *toggleBtn = new QPushButton(topBar);
    toggleBtn->setIcon(QIcon(
        ":/frontend-mechanics/resources/frontend-mechanics/sidebar-open.svg")
    );
    toggleBtn->setIconSize(QSize(24, 24));
    toggleBtn->setFixedSize(36, 36);
    toggleBtn->setCursor(Qt::PointingHandCursor);
    toggleBtn->setStyleSheet("QPushButton { background: transparent; border: none; }");
    topBarLayout->addWidget(toggleBtn);
    topBarLayout->addStretch();

    IconButton *R_toggleBtn = new IconButton(
        QIcon(":/frontend-mechanics/resources/frontend-mechanics/sidebar-open.svg"), 36, topBar
    );
    topBarLayout->addWidget(R_toggleBtn);
    mainPageLayout->addWidget(topBar);

    // ==== Body row: panel + content ==== //
    QWidget *bodyRow = new QWidget(mainPage);
    QHBoxLayout *bodyLayout = new QHBoxLayout(bodyRow);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(8);
    mainPageLayout->addWidget(bodyRow, 1);

    // ==== Panel ==== //
    QWidget *panelWidget = new QWidget(bodyRow);
    panelWidget->setMinimumWidth(0);
    panelWidget->setMaximumWidth(0);
    panelWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    panelWidget->setStyleSheet("background-color: #1a1a1a; border-radius: 12px;");
    QVBoxLayout *panelLayout = new QVBoxLayout(panelWidget);
    panelLayout->setAlignment(Qt::AlignTop);
    panelLayout->setContentsMargins(10, 10, 10, 10);

    bodyLayout->addWidget(panelWidget);

        // * == Home Button == * //
    QPushButton *homeBtn = new QPushButton(panelWidget);
    homeBtn->setIcon(QIcon(":/icons/resources/icons/logo_y2k.png"));
    homeBtn->setIconSize(QSize(28, 28));
    homeBtn->setCursor(Qt::PointingHandCursor);
    homeBtn->setFixedSize(44, 44);
    homeBtn->setToolTip("Home");
    homeBtn->setStyleSheet("QPushButton { background: #333; border-radius: 8px; border: none; }"
        "QPushButton:hover { background: #444; }");
    panelLayout->addWidget(homeBtn, 0, Qt::AlignHCenter);

    IconPanel *hardenBrowserBtn = new IconPanel(
        QIcon(":/frontend-mechanics/resources/frontend-mechanics/harden.svg"),
        28, 48, "8px", "#333", "#444", "Harden Browsers", panelWidget
    );
    panelLayout->addWidget(hardenBrowserBtn, 0, Qt::AlignCenter);

        // * == Editor Button == * //
    IconPanel *editorBtn = new IconPanel(
        QIcon(":/icons/resources/icons/generalSettings.png"),
        28, 48, "8px", "#333", "#444", "Code Editor", panelWidget
    );
    panelLayout->addWidget(editorBtn, 0, Qt::AlignHCenter);
    panelLayout->addStretch();

        // ** Manual way ** //
            // IconPanel *xrayBackupBtn = new IconPanel(
            //     QIcon(":/frontend-mechanics/resources/frontend-mechanics/backup_destination-legacy-new.png"),
            //     28, 48, "8px", "#333", "#444", "Xray Backup System", panelWidget
            // );
        // ** //

    gnrlBtn *xrayBackupBtn = new gnrlBtn(
        QIcon(":/frontend-mechanics/resources/frontend-mechanics/backup_destination-legacy-new.png"),
        28, panelWidget
    );
    panelLayout->addWidget(xrayBackupBtn, 0, Qt::AlignCenter);

    IconPanel *local_llms_main = new IconPanel(
        QIcon(":/icons/resources/icons/local-llm.png"),
        28, 48, "8px", "#333", "#444", "Local LLMs", panelWidget
    );
    panelLayout->addWidget(local_llms_main, 0, Qt::AlignHCenter | Qt::AlignBottom);

        // * == Backups Section == * //
            // ** = Settings Button = ** //
    IconPanel *settingsBtn = new IconPanel(
        QIcon(":/frontend-mechanics/resources/frontend-mechanics/settingsBtn.svg"),
        28, 48, "8px", "#333", "#444", "Tolitica Settings", panelWidget
    );
    panelLayout->addWidget(settingsBtn, 0, Qt::AlignHCenter | Qt::AlignBottom);

    // ==== Content frame ==== //
    QStackedWidget *pageStack = new QStackedWidget(bodyRow);
    pageStack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    bodyLayout->addWidget(pageStack, 1);

    // ==== Right Panel (Chat) ==== //
    QWidget *rightPanelWidget = new QWidget(bodyRow);
    rightPanelWidget->setMinimumWidth(0);
    rightPanelWidget->setMaximumWidth(0);
    rightPanelWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    rightPanelWidget->setStyleSheet("background-color: #1a1a1a; border-radius: 12px");
    QVBoxLayout *rightPanelLayout = new QVBoxLayout(rightPanelWidget);
    rightPanelLayout->setAlignment(Qt::AlignTop);
    rightPanelLayout->setContentsMargins(10, 10, 10, 10);

        // * == Chat Button == * //
    IconPanel *chatBtn = new IconPanel(
        QIcon::fromTheme("user-available", QIcon(":/icons/resources/icons/logo_y2k.png")),
        28, 48, "8px", "#333", "#444", "AI chat", rightPanelWidget
    );
    rightPanelLayout->addWidget(chatBtn, 0, Qt::AlignHCenter);
    rightPanelLayout->addStretch();
    bodyLayout->addWidget(rightPanelWidget);

    // ==== Panel animation ==== //
        // * == left-panel == * //
    QPropertyAnimation *leftPanelAnim = new QPropertyAnimation(panelWidget, "maximumWidth");
    leftPanelAnim->setDuration(200);
    leftPanelAnim->setEasingCurve(QEasingCurve::InOutQuad);

    connect(toggleBtn, &QPushButton::clicked, this, [=]() {
        const bool opening = (panelWidget->maximumWidth() == 0);
        const QString icon = opening
            ? QString(":/frontend-mechanics/resources/frontend-mechanics/sidebar-close.svg")
            : QString(":/frontend-mechanics/resources/frontend-mechanics/sidebar-open.svg");
        toggleBtn->setIcon(QIcon(icon));
        leftPanelAnim->setStartValue(panelWidget->maximumWidth());
        leftPanelAnim->setEndValue(opening ? 130 : 0);
        leftPanelAnim->start();
    });

        // * == right-panel (panelAnim->module) == *
    new panelAnim(rightPanelWidget, R_toggleBtn, 200, 130, this);

    QWidget *homeContainer = new QWidget(pageStack);
    QVBoxLayout *homeContainerLayout = new QVBoxLayout(homeContainer);
    homeContainerLayout->setContentsMargins(0, 0, 0, 0);
    QStackedWidget *homeStack = new QStackedWidget(homeContainer);
    homeContainerLayout->addWidget(homeStack);
    HomeCard *homePage = new HomeCard(homeStack);
    // ==== sub-pages corresponding to their buttons ==== //
    H_SP_gnrlSettings *generalPage = new H_SP_gnrlSettings(homeStack);

    homeStack->addWidget(homePage);               // index 0
    homeStack->addWidget(generalPage);            // index 1
    pageStack->addWidget(homeContainer);

    pageStack->setCurrentIndex(0);

    QWidget *hardenContainer = new QWidget(pageStack);
    QVBoxLayout *hardenContainerLayout = new QVBoxLayout(hardenContainer);
    hardenContainerLayout->setContentsMargins(0, 0, 0, 0);
    QStackedWidget *hardenStack = new QStackedWidget(hardenContainer);
    hardenContainerLayout->addWidget(hardenStack);
    HardenCard *hardenPage = new HardenCard(hardenStack);
    hardenStack->addWidget(hardenPage);
    pageStack->addWidget(hardenContainer);

    QWidget *editorPage = createEditorPage();
    pageStack->addWidget(editorPage);

    QWidget *backupContainer = new QWidget(pageStack);
    QVBoxLayout *backupContainerLayout = new QVBoxLayout(backupContainer);
    backupContainerLayout->setContentsMargins(0, 0, 0, 0);
    QStackedWidget *backupStack = new QStackedWidget(backupContainer);
    backupContainerLayout->addWidget(backupStack);
    xrayBackupCard *backupPage = new xrayBackupCard(backupStack);
    backupStack->addWidget(backupPage);
    pageStack->addWidget(backupContainer);

    //  ==== Placeholder pages for renaming buttons ==== //
    QWidget *localLlmsPage = new QWidget(pageStack);
    pageStack->addWidget(localLlmsPage);

    QWidget *settingsPage = new QWidget(pageStack);
    pageStack->addWidget(settingsPage);

    connect(homeBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(0);
        homeStack->setCurrentIndex(0);
    });
    connect(hardenBrowserBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(1);
        hardenStack->setCurrentIndex(1);
    });
    connect(editorBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(2);
    });
    connect(xrayBackupBtn, &gnrlBtn::clicked, this, [=]() {
        pageStack->setCurrentIndex(3);
        backupStack->setCurrentIndex(3);
    });
    connect(local_llms_main, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(4);
    });
    connect(settingsBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(5);
    });

    // ==== SIGNALS AND CONNECTORS FOR THE ELEMENTS INSIDE THE PAGES ==== //
    connect(homePage->generalBtn(), &DockButton::clicked, this, [=]() {
        homeStack->setCurrentIndex(1);
    });
}

    // ==== THIS EDITOR PAGE IS JUST A PLACEHOLDER ==== //
QWidget *Widget::createEditorPage()
{
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QWidget *toolBar = new QWidget(page);
    QHBoxLayout *toolbarLayout = new QHBoxLayout(toolBar);
    toolbarLayout->setContentsMargins(5, 5, 5, 5);

    QPushButton *newFileBtn = new QPushButton("New", toolBar);
    QPushButton *openFileBtn = new QPushButton("Open", toolBar);
    QPushButton *saveFileBtn = new QPushButton("Save", toolBar);

    toolbarLayout->addWidget(newFileBtn);
    toolbarLayout->addWidget(openFileBtn);
    toolbarLayout->addWidget(saveFileBtn);
    toolbarLayout->addStretch();

    layout->addWidget(toolBar);

    QPlainTextEdit *editor = new QPlainTextEdit(page);
    QFont font("Consolas", 11);
    font.setStyleHint(QFont::Monospace);
    editor->setFont(font);
    editor->setTabStopDistance(4 * QFontMetricsF(editor->font()).horizontalAdvance(' '));
    editor->setStyleSheet(
        "QPlainTextEdit {"
        "   background-color: #1e1e1e;"
        "   color: #d4d4d4;"
        "   border: none;"
        "   padding: 5px;"
        "}"
    );

    layout->addWidget(editor);
    connect(newFileBtn, &QPushButton::clicked, editor, [editor]() {
        editor->clear();
    });

    connect(openFileBtn, &QPushButton::clicked, this, [editor, this]() {
        QString fileName = QFileDialog::getOpenFileName(this, "Open File", "",
            "All Files (*);;C++ Files (*.cpp *.h);;Python Files (*.py);;JSON Files (*.json)");

        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                editor->setPlainText(file.readAll());
                file.close();
            }
        }
    });

    connect(saveFileBtn, &QPushButton::clicked, this, [editor, this]() {
        QString fileName = QFileDialog::getSaveFileName(this, "Save File", "",
            "All Files (*);;C++ Files (*.cpp *.h);;Python Files (*.py);;JSON Files (*.json)");

        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                file.write(editor->toPlainText().toUtf8());
                file.close();
            }
        }
    });
    return page;
}

Widget::~Widget()
{
    delete ui;
}
