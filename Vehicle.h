#ifndef VEHICLE_H
#define VEHICLE_H

#include <QString>
#include <QDataStream>

class Vehicle
{
public:
    Vehicle();
    Vehicle(int id, const QString& type, const QString& brand,
        const QString& model, int year, double weight);

    int getId() const;
    void setId(int id);

    QString getType() const;
    void setType(const QString& type);

    QString getBrand() const;
    void setBrand(const QString& brand);

    QString getModel() const;
    void setModel(const QString& model);

    int getYear() const;
    void setYear(int year);

    double getWeight() const;
    void setWeight(double weight);

    friend QDataStream& operator<<(QDataStream& out, const Vehicle& vehicle);
    friend QDataStream& operator>>(QDataStream& in, Vehicle& vehicle);

private:
    int m_id;
    QString m_type;
    QString m_brand;
    QString m_model;
    int m_year;
    double m_weight;
};

#endif // VEHICLE_H