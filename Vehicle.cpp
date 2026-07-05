#include "Vehicle.h"

Vehicle::Vehicle()
    : m_id(0), m_year(2000), m_weight(0.0)
{
}

Vehicle::Vehicle(int id, const QString& type, const QString& brand,
    const QString& model, int year, double weight)
    : m_id(id), m_type(type), m_brand(brand),
    m_model(model), m_year(year), m_weight(weight)
{
}

int Vehicle::getId() const { return m_id; }
void Vehicle::setId(int id) { m_id = id; }

QString Vehicle::getType() const { return m_type; }
void Vehicle::setType(const QString& type) { m_type = type; }

QString Vehicle::getBrand() const { return m_brand; }
void Vehicle::setBrand(const QString& brand) { m_brand = brand; }

QString Vehicle::getModel() const { return m_model; }
void Vehicle::setModel(const QString& model) { m_model = model; }

int Vehicle::getYear() const { return m_year; }
void Vehicle::setYear(int year) { m_year = year; }

double Vehicle::getWeight() const { return m_weight; }
void Vehicle::setWeight(double weight) { m_weight = weight; }

QDataStream& operator<<(QDataStream& out, const Vehicle& vehicle)
{
    out << vehicle.m_id << vehicle.m_type << vehicle.m_brand
        << vehicle.m_model << vehicle.m_year << vehicle.m_weight;
    return out;
}

QDataStream& operator>>(QDataStream& in, Vehicle& vehicle)
{
    in >> vehicle.m_id >> vehicle.m_type >> vehicle.m_brand
        >> vehicle.m_model >> vehicle.m_year >> vehicle.m_weight;
    return in;
}