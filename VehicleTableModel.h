#ifndef VEHICLETABLEMODEL_H
#define VEHICLETABLEMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include <QVector>
#include "Vehicle.h"

class VehicleTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Columns {
        COL_ID = 0,
        COL_TYPE,
        COL_BRAND,
        COL_MODEL,
        COL_YEAR,
        COL_WEIGHT,
        COL_COUNT
    };

    explicit VehicleTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    void addVehicle(const Vehicle& vehicle);
    bool removeVehicle(int row);
    void updateVehicle(int row, const Vehicle& vehicle);
    void clearAll();

    QList<Vehicle> getAllVehicles() const;
    Vehicle getVehicleAt(int row) const;

    bool saveToFile(const QString& filename);
    bool loadFromFile(const QString& filename);
    bool saveToJson(const QString& filename);
    bool loadFromJson(const QString& filename);
    bool saveToTxt(const QString& filename);
    bool loadFromTxt(const QString& filename);

    void sort(int column, Qt::SortOrder order = Qt::AscendingOrder) override;
    void resetToDefaultOrder();  

    void setFilter(const QString& filterText);
    void clearFilter();

private:
    QList<Vehicle> m_vehicles;
    QVector<int> m_filteredRows;
    QString m_filterText;
    bool m_filterActive;

    bool matchesFilter(const Vehicle& vehicle) const;
    void updateFilteredRows();
    int mapRowToSource(int row) const;
};

#endif // VEHICLETABLEMODEL_H