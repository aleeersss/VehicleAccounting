#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "VehicleTableModel.h"
#include "VehicleDialog.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onAddVehicle();
    void onEditVehicle();
    void onDeleteVehicle();
    void onSaveToFile();
    void onLoadFromFile();
    void onFilterTextChanged(const QString& text);
    void onClearFilter();
    void onRefreshStats();

private:
    void setupUI();
    void setupStyle();
    void updateButtons();
    void updateStats();

    void saveData();
    void loadData();
    QString getDataFilePath() const;

    VehicleTableModel* m_model;
    QTableView* m_tableView;
    QLineEdit* m_filterLineEdit;
    QPushButton* m_clearFilterButton;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
    QPushButton* m_saveButton;
    QPushButton* m_loadButton;
    QPushButton* m_refreshButton;

    QLabel* m_totalLabel;
    QLabel* m_typesLabel;
    QLabel* m_avgWeightLabel;
};

#endif // MAINWINDOW_H