#include "VehicleDialog.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>

VehicleDialog::VehicleDialog(QWidget* parent)
    : QDialog(parent)
{
    setupUI();
}

void VehicleDialog::setupUI()
{
    setWindowTitle("Добавление транспортного средства");
    resize(480, 400);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(25, 25, 25, 25);

    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(12);

    // Тип
    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItems({ "Автомобиль", "Катер", "Самолет",
                           "Космический корабль", "Мотоцикл", "Велосипед" });
    m_typeCombo->setEditable(true);
    m_typeCombo->setPlaceholderText("Выберите или введите тип...");

    // Марка
    m_brandEdit = new QLineEdit(this);
    m_brandEdit->setPlaceholderText("Введите марку (обязательно)...");

    // Модель
    m_modelEdit = new QLineEdit(this);
    m_modelEdit->setPlaceholderText("Введите модель (обязательно)...");

    // Год
    m_yearSpin = new QSpinBox(this);
    m_yearSpin->setRange(1900, 2026);
    m_yearSpin->setValue(2024);

    // Вес
    m_weightSpin = new QDoubleSpinBox(this);
    m_weightSpin->setRange(0, 1000000);
    m_weightSpin->setSingleStep(100);
    m_weightSpin->setSuffix(" кг");
    m_weightSpin->setValue(1000);

    formLayout->addRow("Тип:", m_typeCombo);
    formLayout->addRow("Марка:", m_brandEdit);
    formLayout->addRow("Модель:", m_modelEdit);
    formLayout->addRow("Год выпуска:", m_yearSpin);
    formLayout->addRow("Вес:", m_weightSpin);

    mainLayout->addLayout(formLayout);

    mainLayout->addStretch();

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);

    buttonLayout->addStretch();

    m_cancelButton = new QPushButton("Отмена", this);
    m_okButton = new QPushButton("Добавить", this);
    m_okButton->setDefault(true);

    buttonLayout->addWidget(m_cancelButton);
    buttonLayout->addWidget(m_okButton);

    mainLayout->addLayout(buttonLayout);

    connect(m_okButton, &QPushButton::clicked, this, &VehicleDialog::onOkClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void VehicleDialog::onOkClicked()
{
    // Валидация данных
    if (!validateFields()) {
        return;
    }
    accept();
}

bool VehicleDialog::validateFields()
{
    // Проверка типа
    if (m_typeCombo->currentText().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Пожалуйста, укажите тип транспортного средства.");
        m_typeCombo->setFocus();
        return false;
    }

    // Проверка марки
    if (m_brandEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Пожалуйста, введите марку транспортного средства.");
        m_brandEdit->setFocus();
        return false;
    }

    // Проверка модели
    if (m_modelEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Пожалуйста, введите модель транспортного средства.");
        m_modelEdit->setFocus();
        return false;
    }

    // Проверка года
    if (m_yearSpin->value() < 1900 || m_yearSpin->value() > 2026) {
        QMessageBox::warning(this, "Ошибка", "Год выпуска должен быть в диапазоне от 1900 до 2026.");
        m_yearSpin->setFocus();
        return false;
    }

    // Проверка веса
    if (m_weightSpin->value() <= 0) {
        QMessageBox::warning(this, "Ошибка", "Вес должен быть больше 0.");
        m_weightSpin->setFocus();
        return false;
    }

    return true;
}

void VehicleDialog::setVehicle(const Vehicle& vehicle)
{
    int index = m_typeCombo->findText(vehicle.getType());
    if (index >= 0) {
        m_typeCombo->setCurrentIndex(index);
    }
    else {
        m_typeCombo->setEditText(vehicle.getType());
    }

    m_brandEdit->setText(vehicle.getBrand());
    m_modelEdit->setText(vehicle.getModel());
    m_yearSpin->setValue(vehicle.getYear());
    m_weightSpin->setValue(vehicle.getWeight());

    setWindowTitle("Редактирование");
    m_okButton->setText("Сохранить");
}

Vehicle VehicleDialog::getVehicle() const
{
    return Vehicle(0,
        m_typeCombo->currentText().trimmed(),
        m_brandEdit->text().trimmed(),
        m_modelEdit->text().trimmed(),
        m_yearSpin->value(),
        m_weightSpin->value());
}