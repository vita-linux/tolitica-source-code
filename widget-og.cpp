#include "dockbutton.h"
#include "iconbutton.h"
#include "iconPanel.h"
#include "hardenCard.h"
#include "homecard.h"
#include "widget.h"
#include  "xrayBackupCard.h"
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

#include "panelAnim.h"

Widget::Widget(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    setWindowTitle("Tolitica");
    resize(1280, 720);
    setWindowIcon(QIcon(":/icons/resources/icons/logo_y2k.svg"));

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainWidgetLayout = new QVBoxLayout(centralWidget);
    mainWidgetLayout->setContentsMargins(0, 0, 0, 0);
    QStackedWidget *stackedWidget = new QStackedWidget(this);
    stackedWidget->setCurrentIndex(0);
    mainWidgetLayout->addWidget(stackedWidget);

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
    toggleBtn->setIcon(QIcon(":/frontend-mechanics/resources/frontend-mechanics/sidebar-open.svg"));
    toggleBtn->setIconSize(QSize(24, 24));
    toggleBtn->setFixedSize(36, 36);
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

    bodyLayout->addWidget(panelWidget);  // ← Add LEFT panel FIRST

        // === Home Button ===
    QPushButton *homeBtn = new QPushButton(panelWidget);
    homeBtn->setIcon(QIcon(":/icons/resources/icons/logo_y2k.png"));
    homeBtn->setIconSize(QSize(28, 28));
    homeBtn->setFixedSize(44, 44);
    homeBtn->setToolTip("Home");
    homeBtn->setStyleSheet("QPushButton { background: #333; border-radius: 8px; border: none; }"
        "QPushButton:hover { background: #444; }");
    panelLayout->addWidget(homeBtn, 0, Qt::AlignHCenter);

        // === Harden Browsers Button ===
    QPushButton *hardenBrowserBtn = new QPushButton(panelWidget);
    hardenBrowserBtn->setIcon(QIcon(":/frontend-mechanics/resources/frontend-mechanics/harden.svg"));
    hardenBrowserBtn->setIconSize(QSize(28, 28));
    hardenBrowserBtn->setFixedSize(48, 48);
    hardenBrowserBtn->setToolTip("Harden Browsers");
    hardenBrowserBtn->setStyleSheet("QPushButton { background: #333; border-radius: 8px; border: none; }"
        "QPushButton:hover { background: #444; }");
    panelLayout->addWidget(hardenBrowserBtn, 0, Qt::AlignCenter);

        // === Editor Button ===
    QPushButton *editorBtn = new QPushButton(panelWidget);
    editorBtn->setIcon(QIcon(":/icons/resources/icons/generalSettings.png"));
    editorBtn->setIconSize(QSize(28, 28));
    editorBtn->setFixedSize(48, 48);
    editorBtn->setToolTip("Code Editor");
    editorBtn->setStyleSheet("QPushButton { background: #333; border-radius: 8px; border: none; }"
        "QPushButton:hover { background: #444; }"
    );
    panelLayout->addWidget(editorBtn, 0, Qt::AlignHCenter);
    panelLayout->addStretch();

    IconPanel *xrayBackupBtn = new IconPanel(
        QIcon(":/frontend-mechanics/resources/frontend-mechanics/backup_destination-legacy-new.png"),
        28, 48, "8px", "#333", "#444", "Xray Backup System", panelWidget
    );
    panelLayout->addWidget(xrayBackupBtn, 0, Qt::AlignCenter);

        // === Harden Browsers Button ===
            // -- '_main' as it is the main mechanism to load some models for the regular inqueries
    QPushButton *local_llms_main = new QPushButton(panelWidget);
    local_llms_main->setIcon(QIcon(":/icons/resources/icons/local-llm.png"));
    local_llms_main->setIconSize(QSize(28, 28));
    local_llms_main->setFixedSize(48, 48);
    local_llms_main->setToolTip("Local LLMs");
    local_llms_main->setStyleSheet(
        "QPushButton { background: #333; border-radius: 8px; border:none; }"
        "QPushButton:hover { background: #444; }"
    );
    panelLayout->addWidget(local_llms_main, 0, Qt::AlignHCenter | Qt::AlignBottom);

    // == Backups Section ==

    // === Settings Button ===
    QPushButton *settingsBtn = new QPushButton(panelWidget);
    settingsBtn->setIcon(QIcon(
        ":/frontend-mechanics/resources/frontend-mechanics/settingsBtn.svg"));
    settingsBtn->setIconSize(QSize(28, 28));
    settingsBtn->setFixedSize(48, 48);
    settingsBtn->setToolTip("Tolitica Settings");
    settingsBtn->setStyleSheet(
        "QPushButton { background: #333; border-radius: 8px; border: none; }"
        "QPushButton:hover { background: #444; }"
    );
    panelLayout->addWidget(settingsBtn, 0, Qt::AlignHCenter | Qt::AlignBottom);

    // ==== Content frame ==== //
    QStackedWidget *pageStack = new QStackedWidget(bodyRow);
    pageStack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    bodyLayout->addWidget(pageStack, 1);  // ← Add CONTENT SECOND (after left panel)

    // ==== Right Panel (Chat) ====
    QWidget *rightPanelWidget = new QWidget(bodyRow);
    rightPanelWidget->setMinimumWidth(0);
    rightPanelWidget->setMaximumWidth(0);
    rightPanelWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    rightPanelWidget->setStyleSheet("background-color: #1a1a1a; border-radius: 12px;");
    QVBoxLayout *rightPanelLayout = new QVBoxLayout(rightPanelWidget);
    rightPanelLayout->setAlignment(Qt::AlignTop);
    rightPanelLayout->setContentsMargins(10, 10, 10, 10);

    // === Chat Button ===
    QPushButton *chatBtn = new QPushButton(rightPanelWidget);
    chatBtn->setIcon(QIcon::fromTheme("user-available", QIcon(":/icons/resources/icons/logo_y2k.png")));
    chatBtn->setIconSize(QSize(28, 28));
    chatBtn->setFixedSize(48, 48);
    chatBtn->setToolTip("AI chat");
    chatBtn->setStyleSheet(
        "QPushButton { background: #2d5a2d; border-radius: 10px; border: none; }"
        "QPushButton:hover { background: #3d6a3d; }"
    );
    rightPanelLayout->addWidget(chatBtn, 0, Qt::AlignHCenter);
    rightPanelLayout->addStretch();
    bodyLayout->addWidget(rightPanelWidget); //  ← Add RIGHT panel THIRD (last)

    HomeCard *homePage = new HomeCard(pageStack);
    pageStack->addWidget(homePage);
    pageStack->setCurrentIndex(0);

    HardenCard *hardenPage = new HardenCard(pageStack);
    pageStack->addWidget(hardenPage);

    QWidget *editorPage = createEditorPage();
    pageStack->addWidget(editorPage);

    xrayBackupCard *xrayBckPage = new xrayBackupCard(pageStack);
    pageStack->addWidget(xrayBckPage);

    // Placeholder pages for remaining buttons
    QWidget *localLlmsPage = new QWidget(pageStack);
    pageStack->addWidget(localLlmsPage);

    QWidget *settingsPage = new QWidget(pageStack);
    pageStack->addWidget(settingsPage);

    connect(homeBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(0);
    });
    connect(hardenBrowserBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(1);
    });
    connect(editorBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(2);
    });
    connect(xrayBackupBtn, &QPushButton::clicked, this, [=] {
        pageStack->setCurrentIndex(3);
    })
    connect(local_llms_main, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(4);
    });
    connect(settingsBtn, &QPushButton::clicked, this, [=]() {
        pageStack->setCurrentIndex(5);
    });

    // ==== Panel animation ==== //
        // left-panel
    QPropertyAnimation *panelAnim = new QPropertyAnimation(panelWidget, "maximumWidth");
    panelAnim->setDuration(200);
    panelAnim->setEasingCurve(QEasingCurve::InOutQuad);

    connect(toggleBtn, &QPushButton::clicked, this, [=]() {
        const bool opening = (panelWidget->maximumWidth() == 0);
        const QString icon = opening
            ? QString(":/frontend-mechanics/resources/frontend-mechanics/sidebar-close.svg")
            : QString(":/frontend-mechanics/resources/frontend-mechanics/sidebar-open.svg");
        toggleBtn->setIcon(QIcon(icon));
        panelAnim->setStartValue(panelWidget->maximumWidth());
        panelAnim->setEndValue(opening ? 130 : 0);
        panelAnim->start();
    });

        // right-panel (panelAnim->module)
    new PanelAnim(rightPanelWidget, R_toggleBtn, 200, 130, this);
}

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
        "     background-color: #1e1e1e;"
        "     color: #d4d4d4;"
        "     border: none;"
        "     padding: 5px;"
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
