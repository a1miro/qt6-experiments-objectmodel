#pragma once

#include <QObject>

class CarEngine : public QObject {
    Q_OBJECT
    Q_PROPERTY(int rpm READ rpm WRITE set_rpm NOTIFY rpm_changed)
    Q_PROPERTY(double temperature READ temperature WRITE set_temperature NOTIFY temperature_changed)
    Q_PROPERTY(double oil_pressure READ oil_pressure WRITE set_oil_pressure NOTIFY oil_pressure_changed)
public:
    explicit CarEngine(QObject *parent = nullptr) : QObject(parent), rpm_(0), temperature_(0.0), oil_pressure_(0.0) {}

    int rpm() const { return rpm_; }
    void set_rpm(int value) {
        if (rpm_ != value) {
            rpm_ = value;
            emit rpm_changed();
        }
    }

    double temperature() const { return temperature_; }
    void set_temperature(double value) {
        if (!qFuzzyCompare(temperature_, value)) {
            temperature_ = value;
            emit temperatureChanged();
        }
    }

    double oil_pressure() const { return m_oilPressure; }
    void set_oil_pressure(double value) {
        if (!qFuzzyCompare(m_oilPressure, value)) {
            m_oilPressure = value;
            emit oilPressureChanged();
        }
    }

slots:
    void set_rpm(int value);

signals:
    void coolant_temperature_changed();
    void coolant_level_changed();
    void oil_pressure_changed();
    void oil_level_changed();
    void fuel_consumption_changed();

private:
    int rpm_;
    double coolant_temperature_;
    double coolant_level_;
    double oil_pressure_;
    double oil_level_;
    double fuel_consumption_;
};

