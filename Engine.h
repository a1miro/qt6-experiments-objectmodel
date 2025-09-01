#pragma once

class Engine
{
public:
    // Public Static variables
    static constexpr int RPM_MIN = 0;
    static constexpr int RPM_MAX = 7000;
    static constexpr double COOLANT_TEMP_MIN = -40.0;
    static constexpr double COOLANT_TEMP_MAX = 100.0;
    static constexpr double COOLANT_LEVEL_MIN = 0.0;
    static constexpr double COOLANT_LEVEL_MAX = 1.0;
    static constexpr double OIL_PRESSURE_MIN = 0.0;
    static constexpr double OIL_PRESSURE_MAX = 100.0;
    static constexpr double OIL_LEVEL_MIN = 0.0;
    static constexpr double OIL_LEVEL_MAX = 1.0;
    static constexpr double FUEL_CONSUMPTION_MIN = 0.0;
    static constexpr double FUEL_CONSUMPTION_MAX = 100.0;

public:
    Engine(double volume) : volume_(volume),
                            rpm_(0),
                            coolant_temperature_(0.0),
                            coolant_level_(1.0),
                            oil_pressure_(0.0),
                            oil_level_(1.0),
                            fuel_consumption_(0.0) {}

    // Default copy constructor and assignment operator
    Engine(const Engine& other) = default;
    Engine& operator=(const Engine& other) = default;

    // Default move constructor and assignment operator
    Engine(Engine&& other) noexcept = default;
    Engine& operator=(Engine&& other) noexcept = default;

    // Public methods
    void start();
    void stop();

    // Default destructor
    ~Engine() = default;

    // Setters
    void accelerate(int delta_rpm);
    void decelerate(int delta_rpm);
    void add_coolant(double amount);
    void add_oil(double amount);

    // Getters
    int rpm() const { return rpm_; }

    double coolant_temperature() const { return coolant_temperature_; }
    double coolant_level() const { return coolant_level_; }

    double oil_pressure() const { return oil_pressure_; }
    double oil_level() const { return oil_level_; }

    double fuel_consumption() const { return fuel_consumption_; }

protected:
    void set_rpm(int value) { rpm_ = value; };
    void run();

protected:
    const double volume_;
    int rpm_;
    double coolant_temperature_;
    double coolant_level_;
    double oil_pressure_;
    double oil_level_;
    double fuel_consumption_;
};