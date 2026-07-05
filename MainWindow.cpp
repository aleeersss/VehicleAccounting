#include "MainWindow.h"
#include <QApplication>
#include <QCloseEvent>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QDir>
#include <QFont>
#include <QPalette>
#include <QFrame>
#include <QScrollBar>
#include <QStyleFactory>
#include <QSet>
#include <QFile>
#include <QDebug>
#include <QFileInfo>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUI();
    setupStyle();
    loadData();
    updateButtons();
    updateStats();
    setWindowIcon(QIcon("images/icon_512.png"));
}

MainWindow::~MainWindow()
{
    saveData();
}

void MainWindow::setupStyle()
{
    qApp->setStyle(QStyleFactory::create("Fusion"));

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(245, 247, 250));
    palette.setColor(QPalette::WindowText, QColor(28, 32, 37));
    palette.setColor(QPalette::Base, QColor(255, 255, 255));
    palette.setColor(QPalette::AlternateBase, QColor(250, 252, 255));
    palette.setColor(QPalette::ToolTipBase, QColor(255, 255, 255));
    palette.setColor(QPalette::ToolTipText, QColor(28, 32, 37));
    palette.setColor(QPalette::Text, QColor(28, 32, 37));
    palette.setColor(QPalette::Button, QColor(255, 255, 255));
    palette.setColor(QPalette::ButtonText, QColor(28, 32, 37));
    palette.setColor(QPalette::Highlight, QColor(59, 130, 246));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::PlaceholderText, QColor(148, 163, 184)); 
    qApp->setPalette(palette);

    QString styleSheet = R"(
        QMainWindow {
            background-color: #f5f7fa;
        }

        QMainWindow::title {
            color: #1c2025;
        }

        QTableView {
            background-color: #ffffff;
            border: 1px solid #e2e8f0;
            border-radius: 12px;
            gridline-color: #f1f5f9;
            selection-background-color: #dbeafe;
            selection-color: #1e40af;
            font-size: 14px;
            color: #1f2937;
        }
        QTableView::item {
            padding: 12px 8px;
            border-bottom: 1px solid #f1f5f9;
        }
        QHeaderView::section {
            background-color: #f8fafc;
            color: #64748b;
            padding: 14px 8px;
            border: none;
            border-bottom: 2px solid #e2e8f0;
            font-weight: 600;
            font-size: 13px;
            text-transform: uppercase;
            letter-spacing: 0.5px;
        }

        QPushButton {
            border-radius: 10px;
            padding: 10px 20px;
            font-weight: 500;
            font-size: 14px;
            min-height: 42px;
        }
        QPushButton:hover {
            background-color: #f1f5f9;
        }
        QPushButton:pressed {
            background-color: #e2e8f0;
        }

        #primaryButton {
            background-color: #3b82f6;
            color: white;
            border: none;
            font-weight: 600;
        }
        #primaryButton:hover {
            background-color: #2563eb;
        }
        #primaryButton:pressed {
            background-color: #1d4ed8;
        }

        #dangerButton {
            color: #ef4444;
            border: 1px solid #fecaca;
        }
        #dangerButton:hover {
            background-color: #fef2f2;
            border-color: #f87171;
        }

        #successButton {
            background-color: #10b981;
            color: white;
            border: none;
        }
        #successButton:hover {
            background-color: #059669;
        }

        QLineEdit {
            background-color: #ffffff;
            border: 2px solid #e2e8f0;
            border-radius: 10px;
            padding: 12px 16px;
            font-size: 14px;
            selection-background-color: #bfdbfe;
            color: #1f2937;
        }
        QLineEdit:focus {
            border: 2px solid #3b82f6;
            background-color: #ffffff;
        }

        QLineEdit::placeholder {
            color: #94a3b8;
            font-style: italic;
        }

        QFrame#statCard {
            background-color: #ffffff;
            border: 1px solid #e2e8f0;
            border-radius: 16px;
            padding: 16px;
        }

        QLabel#titleLabel {
            font-size: 28px;
            font-weight: 300;
            color: #1e2937;
            letter-spacing: -0.8px;
        }
        QLabel#subtitleLabel {
            font-size: 15px;
            color: #64748b;
        }
        QLabel#statsValue {
            font-size: 22px;
            font-weight: 600;
            color: #1e2937;
        }
        QLabel#statsLabel {
            font-size: 13px;
            color: #64748b;
            font-weight: 500;
        }
    )";

    this->setStyleSheet(styleSheet);

    QFont font("Segoe UI", 10);
    font.setStyleHint(QFont::System);
    qApp->setFont(font);
}

void MainWindow::setupUI()
{
    setWindowTitle("Vehicle Manager");
    resize(1100, 700);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(32, 24, 32, 24);

    QHBoxLayout* topLayout = new QHBoxLayout();

    QVBoxLayout* titleLayout = new QVBoxLayout();
    QLabel* titleLabel = new QLabel("Vehicle Manager", this);
    titleLabel->setObjectName("titleLabel");
    titleLayout->addWidget(titleLabel);

    QLabel* subtitleLabel = new QLabel("Управление парком транспортных средств", this);
    subtitleLabel->setObjectName("subtitleLabel");
    titleLayout->addWidget(subtitleLabel);

    topLayout->addLayout(titleLayout);
    topLayout->addStretch();

    QHBoxLayout* statsLayout = new QHBoxLayout();
    statsLayout->setSpacing(24);

    auto createStatCard = [this](const QString& label, QLabel*& valueLabel) -> QWidget* {
        QFrame* card = new QFrame(this);
        card->setObjectName("statCard");
        card->setStyleSheet("QFrame#statCard { background-color: #ffffff; border: 1px solid #e2e8f0; border-radius: 16px; }");

        QVBoxLayout* layout = new QVBoxLayout(card);
        layout->setSpacing(6);
        layout->setContentsMargins(20, 20, 20, 20);

        QLabel* labelWidget = new QLabel(label, this);
        labelWidget->setObjectName("statsLabel");
        labelWidget->setAlignment(Qt::AlignCenter);

        valueLabel = new QLabel("0", this);
        valueLabel->setObjectName("statsValue");
        valueLabel->setAlignment(Qt::AlignCenter);

        layout->addWidget(valueLabel);
        layout->addWidget(labelWidget);

        return card;
        };

    m_totalLabel = nullptr;
    m_typesLabel = nullptr;
    m_avgWeightLabel = nullptr;

    statsLayout->addWidget(createStatCard("Всего записей", m_totalLabel));
    statsLayout->addWidget(createStatCard("Типов", m_typesLabel));
    statsLayout->addWidget(createStatCard("Средний вес", m_avgWeightLabel));

    topLayout->addLayout(statsLayout);
    mainLayout->addLayout(topLayout);

    QHBoxLayout* filterLayout = new QHBoxLayout();
    filterLayout->setSpacing(12);

    m_filterLineEdit = new QLineEdit(this);
    m_filterLineEdit->setPlaceholderText("Поиск по ID, типу, марке, модели...");
    filterLayout->addWidget(m_filterLineEdit);

    m_clearFilterButton = new QPushButton("Очистить", this);
    m_clearFilterButton->setStyleSheet("min-width: 80px;");
    filterLayout->addWidget(m_clearFilterButton);

    m_refreshButton = new QPushButton("Обновить", this);
    m_refreshButton->setObjectName("primaryButton");
    m_refreshButton->setStyleSheet("min-width: 80px;");
    filterLayout->addWidget(m_refreshButton);

    filterLayout->addStretch();
    mainLayout->addLayout(filterLayout);

    m_model = new VehicleTableModel(this);
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_model);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setSortingEnabled(true);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    m_tableView->verticalHeader()->setVisible(false);
    m_tableView->setFont(QFont("Segoe UI", 12));
    m_tableView->setShowGrid(false);

    m_tableView->setColumnWidth(0, 60);
    m_tableView->setColumnWidth(1, 200);
    m_tableView->setColumnWidth(2, 160);
    m_tableView->setColumnWidth(3, 160);
    m_tableView->setColumnWidth(4, 80);
    m_tableView->setColumnWidth(5, 120);

    mainLayout->addWidget(m_tableView);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);

    m_addButton = new QPushButton("+ Добавить", this);
    m_addButton->setObjectName("primaryButton");

    m_editButton = new QPushButton("✎ Редактировать", this);
    m_editButton->setStyleSheet("min-width: 100px;");

    m_deleteButton = new QPushButton("✕ Удалить", this);
    m_deleteButton->setObjectName("dangerButton");
    m_deleteButton->setStyleSheet("min-width: 100px;");

    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    m_editButton->setToolTip("Выберите строку для редактирования");
    m_deleteButton->setToolTip("Выберите строку для удаления");

    m_saveButton = new QPushButton("Сохранить", this);
    m_saveButton->setObjectName("successButton");
    m_saveButton->setStyleSheet("min-width: 100px;");

    m_loadButton = new QPushButton("Загрузить", this);
    m_loadButton->setStyleSheet("min-width: 100px;");

    buttonLayout->addWidget(m_saveButton);
    buttonLayout->addWidget(m_loadButton);

    mainLayout->addLayout(buttonLayout);

    QFrame* footerLine = new QFrame(this);
    footerLine->setFrameShape(QFrame::HLine);
    footerLine->setStyleSheet("background-color: #e9ecef; max-height: 1px;");
    mainLayout->addWidget(footerLine);

    QHBoxLayout* footerLayout = new QHBoxLayout();
    QLabel* footerLabel = new QLabel("© 2026 Vehicle Manager", this);
    footerLabel->setStyleSheet("color: #9aa0a6; font-size: 12px;");
    footerLayout->addWidget(footerLabel);

    footerLayout->addStretch();

    mainLayout->addLayout(footerLayout);

    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddVehicle);
    connect(m_editButton, &QPushButton::clicked, this, &MainWindow::onEditVehicle);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteVehicle);
    connect(m_saveButton, &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    connect(m_loadButton, &QPushButton::clicked, this, &MainWindow::onLoadFromFile);
    connect(m_filterLineEdit, &QLineEdit::textChanged, this, &MainWindow::onFilterTextChanged);
    connect(m_clearFilterButton, &QPushButton::clicked, this, &MainWindow::onClearFilter);
    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::onRefreshStats);
    connect(m_tableView->selectionModel(), &QItemSelectionModel::selectionChanged,
        this, &MainWindow::updateButtons);
}

void MainWindow::updateStats()
{
    if (!m_totalLabel || !m_typesLabel || !m_avgWeightLabel) {
        return;
    }

    QList<Vehicle> vehicles = m_model->getAllVehicles();
    int total = vehicles.size();

    QSet<QString> types;
    double totalWeight = 0;

    for (const Vehicle& v : vehicles) {
        types.insert(v.getType());
        totalWeight += v.getWeight();
    }

    double avgWeight = total > 0 ? totalWeight / total : 0;

    m_totalLabel->setText(QString::number(total));
    m_typesLabel->setText(QString::number(types.size()));
    m_avgWeightLabel->setText(QString::number(avgWeight, 'f', 0) + " кг");
}

void MainWindow::onRefreshStats()
{
    updateStats();
    QMessageBox::information(this, "Обновлено", "Статистика обновлена");
}

void MainWindow::onAddVehicle()
{
    VehicleDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Vehicle vehicle = dialog.getVehicle();
        int maxId = 0;
        for (const Vehicle& v : m_model->getAllVehicles()) {
            if (v.getId() > maxId) {
                maxId = v.getId();
            }
        }
        vehicle.setId(maxId + 1);
        m_model->addVehicle(vehicle);
        updateStats();
    }
}

void MainWindow::onEditVehicle()
{
    QModelIndex currentIndex = m_tableView->currentIndex();

    if (!currentIndex.isValid()) {
        QMessageBox::information(this, "Подсказка",
            "Сначала выберите строку для редактирования.\n\n"
            "Для этого кликните на нужную запись в таблице.");
        return;
    }

    int row = currentIndex.row();
    Vehicle vehicle = m_model->getVehicleAt(row);

    VehicleDialog dialog(this);
    dialog.setVehicle(vehicle);
    dialog.setWindowTitle("Редактирование транспортного средства");

    if (dialog.exec() == QDialog::Accepted) {
        Vehicle updatedVehicle = dialog.getVehicle();
        updatedVehicle.setId(vehicle.getId());
        m_model->updateVehicle(row, updatedVehicle);
        updateStats();
    }
}

void MainWindow::onDeleteVehicle()
{
    QModelIndex currentIndex = m_tableView->currentIndex();

    if (!currentIndex.isValid()) {
        QMessageBox::information(this, "Подсказка",
            "Сначала выберите строку для удаления.\n\n"
            "Для этого кликните на нужную запись в таблице.");
        return;
    }

    int row = currentIndex.row();
    QString type = m_model->data(m_model->index(row, VehicleTableModel::COL_TYPE)).toString();
    QString brand = m_model->data(m_model->index(row, VehicleTableModel::COL_BRAND)).toString();
    QString model = m_model->data(m_model->index(row, VehicleTableModel::COL_MODEL)).toString();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение удаления",
        QString("Вы действительно хотите удалить запись:\n\n"
            "Тип: %1\n"
            "Марка: %2\n"
            "Модель: %3\n\n"
            "Это действие нельзя отменить!")
        .arg(type).arg(brand).arg(model),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        m_model->removeVehicle(row);
        updateStats();
    }
}

void MainWindow::onSaveToFile()
{
    QString filter = "Binary files (*.dat);;JSON files (*.json);;Text files (*.txt)";
    QString defaultPath = QDir::homePath() + "/vehicles_data.dat";

    QString filename = QFileDialog::getSaveFileName(this,
        "Сохранить данные",
        defaultPath,
        filter);

    if (filename.isEmpty()) return;

    bool success = false;
    QString ext = QFileInfo(filename).suffix().toLower();

    if (ext == "json") {
        success = m_model->saveToJson(filename);
    }
    else if (ext == "txt") {
        success = m_model->saveToTxt(filename);
    }
    else {
        success = m_model->saveToFile(filename);
    }

    if (success) {
        QMessageBox::information(this, "Успех", "Данные успешно сохранены");
    }
    else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл");
    }
}

void MainWindow::onLoadFromFile()
{
    QString filter = "All supported files (*.dat *.json *.txt);;Binary files (*.dat);;JSON files (*.json);;Text files (*.txt)";

    QString filename = QFileDialog::getOpenFileName(this,
        "Загрузить данные",
        QDir::homePath(),
        filter);

    if (filename.isEmpty()) return;

    bool success = false;
    QString ext = QFileInfo(filename).suffix().toLower();

    if (ext == "json") {
        success = m_model->loadFromJson(filename);
    }
    else if (ext == "txt") {
        success = m_model->loadFromTxt(filename);
    }
    else {
        success = m_model->loadFromFile(filename);
    }

    if (success) {
        QMessageBox::information(this, "Успех", "Данные успешно загружены");
        updateStats();
    }
    else {
        QMessageBox::critical(this, "Ошибка", "Не удалось загрузить файл");
    }
}

void MainWindow::onFilterTextChanged(const QString& text)
{
    m_model->setFilter(text);
}

void MainWindow::onClearFilter()
{
    m_filterLineEdit->clear();
    m_model->clearFilter();

    m_tableView->setSortingEnabled(false);
    m_model->resetToDefaultOrder();                   
    m_tableView->horizontalHeader()->setSortIndicator(-1, Qt::AscendingOrder);
    m_tableView->setSortingEnabled(true);

    m_tableView->setColumnWidth(0, 60);
    m_tableView->setColumnWidth(1, 200);
    m_tableView->setColumnWidth(2, 160);
    m_tableView->setColumnWidth(3, 160);
    m_tableView->setColumnWidth(4, 80);
    m_tableView->setColumnWidth(5, 120);

    updateStats();
    QMessageBox::information(this, "Сброс", "Фильтр и сортировка сброшены");
}

void MainWindow::updateButtons()
{
    m_editButton->setEnabled(true);
    m_deleteButton->setEnabled(true);
}

QString MainWindow::getDataFilePath() const
{
    return QApplication::applicationDirPath() + "/vehicles_data.dat";
}

void MainWindow::saveData()
{
    QString filePath = getDataFilePath();
    if (m_model->saveToFile(filePath)) {
        qDebug() << "Data saved to:" << filePath;
    }
    else {
        qDebug() << "Failed to save data!";
    }
}

void MainWindow::loadData()
{
    QString filePath = getDataFilePath();
    QFile file(filePath);

    if (file.exists()) {
        if (m_model->loadFromFile(filePath)) {
            qDebug() << "Data loaded from:" << filePath;
            updateStats();
        }
        else {
            qDebug() << "Failed to load data!";
        }
    }
    else {
        qDebug() << "No saved data found, creating default data.";
        m_model->addVehicle(Vehicle(1, "Автомобиль", "Tesla", "Model S", 2023, 2100));
        m_model->addVehicle(Vehicle(2, "Катер", "Yamaha", "242X", 2022, 1800));
        m_model->addVehicle(Vehicle(3, "Самолет", "Boeing", "787 Dreamliner", 2021, 120000));
        m_model->addVehicle(Vehicle(4, "Космический корабль", "SpaceX", "Starship", 2024, 150000));
        m_model->addVehicle(Vehicle(5, "Мотоцикл", "Harley-Davidson", "Fat Boy", 2022, 350));
        m_model->addVehicle(Vehicle(6, "Велосипед", "Trek", "Domane SLR", 2023, 8));
        saveData();
        updateStats();
    }
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    saveData();
    event->accept();
}