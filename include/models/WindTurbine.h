#pragma once

#include "interfaces/IEnergyAsset.h"

/**
 * @brief A wind turbine energy asset.
 *
 * Produces energy proportional to wind speed. Performs best on Windy
 * days, moderately on Cloudy days, and is curtailed during storms
 * for safety. Efficiency degrades 0.5% per year.
 *
 * Weather efficiency multipliers:
 *   Windy  = 1.00  (optimal wind speed)
 *   Cloudy = 0.50  (moderate gusts)
 *   Sunny  = 0.30  (typically calm, light breeze)
 *   Stormy = 0.20  (turbine curtailed for safety)
 */
class WindTurbine : public IEnergyAsset {
public:
    /**
     * @param capEx           One-time capital cost (USD).
     * @param annualOpEx      Yearly maintenance cost (USD).
     * @param dailyBaseYield  Peak daily output under ideal wind (kWh).
     */
    WindTurbine(double capEx, double annualOpEx, double dailyBaseYield);

    // ── IWeatherObserver ────────────────────────────────────────────
    void onWeatherUpdate(WeatherState newState) override;

    // ── IEnergyAsset ────────────────────────────────────────────────
    double calculateDailyYield() const override;
    double getCapEx() const override;
    double getAnnualOpEx() const override;
    void   applyDepreciation() override;
    std::string getAssetName() const override;

private:
    double getWeatherEfficiency() const;

    double capitalExpenditure_;
    double annualOperatingExpenditure_;
    double dailyBaseYield_kWh_;
    double efficiencyFactor_;
    WeatherState currentWeatherState_;

    static constexpr double DEPRECIATION_RATE = 0.005;   // 0.5 % per year
};
