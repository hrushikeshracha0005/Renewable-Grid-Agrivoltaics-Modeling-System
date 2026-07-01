#pragma once

#include "interfaces/IEnergyAsset.h"

/**
 * @brief An agrivoltaic tract — dual-yield asset producing both
 *        solar energy and agricultural crop revenue.
 *
 * The energy yield is slightly lower than a standard SolarPanel
 * because panels are spaced further apart to allow crop growth.
 * The crop revenue acts as a daily financial offset that reduces
 * the effective operating expenditure of the asset.
 *
 * Energy weather efficiency:
 *   Sunny  = 0.90  (slightly less than pure solar due to spacing)
 *   Cloudy = 0.35
 *   Windy  = 0.60
 *   Stormy = 0.05
 *
 * Crop weather factor (applied to daily crop revenue):
 *   Sunny  = 1.00  (ideal growing conditions)
 *   Cloudy = 0.70  (reduced photosynthesis)
 *   Windy  = 0.80  (mild crop stress)
 *   Stormy = 0.10  (crop damage risk)
 */
class AgrivoltaicTract : public IEnergyAsset {
public:
    /**
     * @param capEx              One-time capital cost (USD).
     * @param annualOpEx         Yearly maintenance cost (USD).
     * @param dailyBaseYield     Peak daily energy output (kWh).
     * @param annualCropRevenue  Gross annual revenue from crops (USD).
     */
    AgrivoltaicTract(double capEx, double annualOpEx,
                     double dailyBaseYield, double annualCropRevenue);

    // ── IWeatherObserver ────────────────────────────────────────────
    void onWeatherUpdate(WeatherState newState) override;

    // ── IEnergyAsset ────────────────────────────────────────────────
    double calculateDailyYield() const override;
    double getCapEx() const override;
    double getAnnualOpEx() const override;
    void   applyDepreciation() override;
    std::string getAssetName() const override;

    /**
     * @brief Returns the weather-adjusted daily crop revenue.
     *
     * This is the "second yield" of the agrivoltaic system.
     * The simulation engine sums these daily offsets and subtracts
     * them from the base OpEx to compute net annual operating cost.
     *
     * @return Daily crop revenue offset in USD.
     */
    double getDailyFinancialOffset() const override;

private:
    double getEnergyWeatherEfficiency() const;
    double getCropWeatherFactor() const;

    double capitalExpenditure_;
    double annualOperatingExpenditure_;
    double dailyBaseYield_kWh_;
    double annualCropRevenue_;
    double efficiencyFactor_;
    WeatherState currentWeatherState_;

    static constexpr double DEPRECIATION_RATE = 0.005;    // 0.5 % per year
    static constexpr double DAYS_PER_YEAR     = 365.0;
};
