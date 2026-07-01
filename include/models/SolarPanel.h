#pragma once

#include "interfaces/IEnergyAsset.h"

/**
 * @brief A standard photovoltaic solar panel asset.
 *
 * Produces energy proportional to sunlight. Performs best on Sunny
 * days and poorly during storms. Efficiency degrades 0.5% per year.
 *
 * Weather efficiency multipliers:
 *   Sunny  = 1.00  (full irradiance)
 *   Cloudy = 0.40  (diffuse light only)
 *   Windy  = 0.70  (minor panel vibration loss)
 *   Stormy = 0.10  (heavy cloud cover, rain)
 */
class SolarPanel : public IEnergyAsset {
public:
    /**
     * @param capEx           One-time capital cost (USD).
     * @param annualOpEx      Yearly maintenance cost (USD).
     * @param dailyBaseYield  Peak daily output under ideal conditions (kWh).
     */
    SolarPanel(double capEx, double annualOpEx, double dailyBaseYield);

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
