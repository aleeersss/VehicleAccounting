#include "VehicleTableModel.h"
#include <QFile>
#include <QDataStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
#include <QDebug>

VehicleTableModel::VehicleTableModel(QObject* parent)
    : QAbstractTableModel(parent), m_filterActive(false)
{
}

int VehicleTableModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    if (m_filterActive) return m_filteredRows.size();
    return m_vehicles.size();
}

int VehicleTableModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return COL_COUNT;
}

QVariant VehicleTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= rowCount() || index.column() >= COL_COUNT)
        return QVariant();

    int sourceRow = mapRowToSource(index.row());
    if (sourceRow < 0 || sourceRow >= m_vehicles.size())
        return QVariant();

    const Vehicle& vehicle = m_vehicles[sourceRow];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
        case COL_ID:    return vehicle.getId();
        case COL_TYPE:  return vehicle.getType();
        case COL_BRAND: return vehicle.getBrand();
        case COL_MODEL: return vehicle.getModel();
        case COL_YEAR:  return vehicle.getYear();
        case COL_WEIGHT:return QString::number(vehicle.getWeight(), 'f', 2);
        }
    }
    return QVariant();
}

QVariant VehicleTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case COL_ID:    return "ID";
        case COL_TYPE:  return "Тип";
        case COL_BRAND: return "Марка";
        case COL_MODEL: return "Модель";
        case COL_YEAR:  return "Год";
        case COL_WEIGHT:return "Вес (кг)";
        }
    }
    return QVariant();
}

bool VehicleTableModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
    if (!index.isValid() || role != Qt::EditRole || index.row() >= rowCount())
        return false;

    int sourceRow = mapRowToSource(index.row());
    if (sourceRow < 0 || sourceRow >= m_vehicles.size())
        return false;

    Vehicle& vehicle = m_vehicles[sourceRow];
    switch (index.column()) {
    case COL_ID:    vehicle.setId(value.toInt()); break;
    case COL_TYPE:  vehicle.setType(value.toString()); break;
    case COL_BRAND: vehicle.setBrand(value.toString()); break;
    case COL_MODEL: vehicle.setModel(value.toString()); break;
    case COL_YEAR:  vehicle.setYear(value.toInt()); break;
    case COL_WEIGHT:vehicle.setWeight(value.toDouble()); break;
    default: return false;
    }

    emit dataChanged(index, index);
    return true;
}

Qt::ItemFlags VehicleTableModel::flags(const QModelIndex& index) const
{
    if (!index.isValid()) return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

void VehicleTableModel::addVehicle(const Vehicle& vehicle)
{
    beginInsertRows(QModelIndex(), m_vehicles.size(), m_vehicles.size());
    m_vehicles.append(vehicle);
    endInsertRows();
    updateFilteredRows();
}

bool VehicleTableModel::removeVehicle(int row)
{
    if (row < 0 || row >= rowCount()) return false;
    int sourceRow = mapRowToSource(row);
    if (sourceRow < 0 || sourceRow >= m_vehicles.size()) return false;

    beginRemoveRows(QModelIndex(), row, row);
    m_vehicles.removeAt(sourceRow);
    endRemoveRows();
    updateFilteredRows();
    return true;
}

void VehicleTableModel::updateVehicle(int row, const Vehicle& vehicle)
{
    if (row < 0 || row >= rowCount()) return;
    int sourceRow = mapRowToSource(row);
    if (sourceRow < 0 || sourceRow >= m_vehicles.size()) return;

    m_vehicles[sourceRow] = vehicle;
    emit dataChanged(index(row, 0), index(row, COL_COUNT - 1));
}

void VehicleTableModel::clearAll()
{
    beginResetModel();
    m_vehicles.clear();
    m_filteredRows.clear();
    m_filterActive = false;
    endResetModel();
}

QList<Vehicle> VehicleTableModel::getAllVehicles() const
{
    return m_vehicles;
}

Vehicle VehicleTableModel::getVehicleAt(int row) const
{
    if (row < 0 || row >= rowCount()) return Vehicle();
    int sourceRow = mapRowToSource(row);
    if (sourceRow < 0 || sourceRow >= m_vehicles.size()) return Vehicle();
    return m_vehicles[sourceRow];
}

// СОХРАНЕНИЕ И ЗАГРУЗКА

bool VehicleTableModel::saveToFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false;
    QDataStream out(&file);
    for (const Vehicle& vehicle : m_vehicles) {
        out << vehicle;
    }
    file.close();
    return true;
}

bool VehicleTableModel::loadFromFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return false;

    QDataStream in(&file);
    QList<Vehicle> vehicles;
    while (!in.atEnd()) {
        Vehicle v;
        in >> v;
        vehicles.append(v);
    }
    file.close();

    beginResetModel();
    m_vehicles = vehicles;
    m_filterActive = false;
    m_filterText.clear();
    endResetModel();
    updateFilteredRows();
    return true;
}

bool VehicleTableModel::saveToJson(const QString& filename)
{
    QJsonArray jsonArray;
    for (const Vehicle& v : m_vehicles) {
        QJsonObject obj;
        obj["id"] = v.getId();
        obj["type"] = v.getType();
        obj["brand"] = v.getBrand();
        obj["model"] = v.getModel();
        obj["year"] = v.getYear();
        obj["weight"] = v.getWeight();
        jsonArray.append(obj);
    }
    QJsonDocument doc(jsonArray);
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false;
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

bool VehicleTableModel::loadFromJson(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return false;

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isArray()) return false;

    QList<Vehicle> vehicles;
    QJsonArray array = doc.array();
    for (const QJsonValue& val : array) {
        QJsonObject obj = val.toObject();
        Vehicle v(
            obj["id"].toInt(0),
            obj["type"].toString(),
            obj["brand"].toString(),
            obj["model"].toString(),
            obj["year"].toInt(0),
            obj["weight"].toDouble(0.0)
        );
        vehicles.append(v);
    }

    beginResetModel();
    m_vehicles = vehicles;
    m_filterActive = false;
    m_filterText.clear();
    endResetModel();
    updateFilteredRows();
    return true;
}

bool VehicleTableModel::saveToTxt(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&file);
    out << "ID\tТип\tМарка\tМодель\tГод\tВес(кг)\n";
    out << "----------------------------------------------------------------\n";
    for (const Vehicle& v : m_vehicles) {
        out << v.getId() << "\t"
            << v.getType() << "\t"
            << v.getBrand() << "\t"
            << v.getModel() << "\t"
            << v.getYear() << "\t"
            << QString::number(v.getWeight(), 'f', 2) << "\n";
    }
    file.close();
    return true;
}

bool VehicleTableModel::loadFromTxt(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;

    QTextStream in(&file);
    QString line = in.readLine(); // заголовок
    QList<Vehicle> vehicles;

    while (!in.atEnd()) {
        line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith("-")) continue;

        QStringList parts = line.split('\t');
        if (parts.size() >= 6) {
            Vehicle v(
                parts[0].toInt(),
                parts[1].trimmed(),
                parts[2].trimmed(),
                parts[3].trimmed(),
                parts[4].toInt(),
                parts[5].toDouble()
            );
            vehicles.append(v);
        }
    }
    file.close();

    beginResetModel();
    m_vehicles = vehicles;
    m_filterActive = false;
    m_filterText.clear();
    endResetModel();
    updateFilteredRows();
    return true;
}

// СОРТИРОВКА И ФИЛЬТРАЦИЯ

void VehicleTableModel::resetToDefaultOrder()
{
    beginResetModel();
    std::sort(m_vehicles.begin(), m_vehicles.end(),
        [](const Vehicle& a, const Vehicle& b) {
            return a.getId() < b.getId();
        });
    updateFilteredRows();
    endResetModel();
}

void VehicleTableModel::sort(int column, Qt::SortOrder order)
{
    if (column < 0) {
        resetToDefaultOrder();
        return;
    }
    if (column >= COL_COUNT) return;

    beginResetModel();
    std::sort(m_vehicles.begin(), m_vehicles.end(),
        [column, order](const Vehicle& a, const Vehicle& b) {
            if (&a == &b) return false;

            int result = 0;
            switch (column) {
            case COL_ID:    result = (a.getId() < b.getId()) ? -1 : (a.getId() > b.getId() ? 1 : 0); break;
            case COL_TYPE:  result = QString::compare(a.getType(), b.getType(), Qt::CaseInsensitive); break;
            case COL_BRAND: result = QString::compare(a.getBrand(), b.getBrand(), Qt::CaseInsensitive); break;
            case COL_MODEL: result = QString::compare(a.getModel(), b.getModel(), Qt::CaseInsensitive); break;
            case COL_YEAR:  result = (a.getYear() < b.getYear()) ? -1 : (a.getYear() > b.getYear() ? 1 : 0); break;
            case COL_WEIGHT:result = (a.getWeight() < b.getWeight()) ? -1 : (a.getWeight() > b.getWeight() ? 1 : 0); break;
            default: return false;
            }

            if (result == 0) {
                result = (a.getId() < b.getId()) ? -1 : (a.getId() > b.getId() ? 1 : 0);
            }

            return order == Qt::AscendingOrder ? (result < 0) : (result > 0);
        });

    endResetModel();
    updateFilteredRows();
}

void VehicleTableModel::setFilter(const QString& filterText)
{
    m_filterText = filterText.trimmed();
    m_filterActive = !m_filterText.isEmpty();
    updateFilteredRows();
}

void VehicleTableModel::clearFilter()
{
    m_filterText.clear();
    m_filterActive = false;
    updateFilteredRows();
}

bool VehicleTableModel::matchesFilter(const Vehicle& vehicle) const
{
    if (m_filterText.isEmpty()) return true;
    QString filter = m_filterText.toLower();
    return vehicle.getType().toLower().contains(filter) ||
        vehicle.getBrand().toLower().contains(filter) ||
        vehicle.getModel().toLower().contains(filter) ||
        QString::number(vehicle.getId()).contains(filter) ||
        QString::number(vehicle.getYear()).contains(filter) ||
        QString::number(vehicle.getWeight()).contains(filter);
}

void VehicleTableModel::updateFilteredRows()
{
    beginResetModel();
    m_filteredRows.clear();

    if (m_filterActive) {
        for (int i = 0; i < m_vehicles.size(); ++i) {
            if (matchesFilter(m_vehicles[i]))
                m_filteredRows.append(i);
        }
    }
    else {
        for (int i = 0; i < m_vehicles.size(); ++i)
            m_filteredRows.append(i);
    }
    endResetModel();
}

int VehicleTableModel::mapRowToSource(int row) const
{
    if (row < 0 || row >= m_filteredRows.size())
        return -1;
    return m_filteredRows[row];
}