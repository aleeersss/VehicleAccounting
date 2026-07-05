#ifndef VEHICLEDIALOG_H
#define VEHICLEDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include "Vehicle.h"

class VehicleDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VehicleDialog(QWidget* parent = nullptr);

    void setVehicle(const Vehicle& vehicle);
    Vehicle getVehicle() const;

private slots:
    void onOkClicked();

private:
    void setupUI();
    bool validateFields();  

    QComboBox* m_typeCombo;
    QLineEdit* m_brandEdit;
    QLineEdit* m_modelEdit;
    QSpinBox* m_yearSpin;
    QDoubleSpinBox* m_weightSpin;

    QPushButton* m_okButton;
    QPushButton* m_cancelButton;
};

#endif // VEHICLEDIALOG_H