#include "models/AgrivoltaicTract.h"

// ════════════════════════════════════════════════════════════════════
//  Construction
// ════════════════════════════════════════════════════════════════════

AgrivoltaicTract::AgrivoltaicTract(double capEx, double annualOpEx,
                                   double dailyBaseYield, double annualCropRevenue)
    : capitalExpenditure_(capEx)
    , annualOperatingExpenditure_(annualOpEx)
    , dailyBaseYield_kWh_(dailyBaseYield)
    , annualCropRevenue_(annualCropRevenue)
    , efficiencyFactor_(1.0)
    , currentWeatherState_(WeatherState::Sunny)
{
}

// ════════════════════════════════════════════════════════════════════
//  IWeatherObserver
// ════════════════════════════════════════════════════════════════════

void AgrivoltaicTract::onWeatherUpdate(WeatherState newState) {
    currentWeatherState_ = newState;
}

// ════════════════════════════════════════════════════════════════════
//  IEnergyAsset — Energy Yield
// ════════════════════════════════════════════════════════════════════

double AgrivoltaicTract::calculateDailyYield() const {
    return dailyBaseYield_kWh_ * getEnergyWeatherEfficiency() * efficiencyFactor_;
}

// ════════════════════════════════════════════════════════════════════
//  IEnergyAsset — Financial Accessors
// ════════════════════════════════════════════════════════════════════

double AgrivoltaicTract::getCapEx() const {
    return capitalExpenditure_;
}

double AgrivoltaicTract::getAnnualOpEx() const {
    // Returns the BASE operating expenditure (before crop offset).
    // The simulation engine subtracts the accumulated daily crop
    // revenue from this value when computing net annual costs.
    return annualOperatingExpenditure_;
}

// ════════════════════════════════════════════════════════════════════
//  IEnergyAsset — Depreciation
// ════════════════════════════════════════════════════════════════════

void AgrivoltaicTract::applyDepreciation() {
    efficiencyFactor_ *= (1.0 - DEPRECIATION_RATE);
}

std::string AgrivoltaicTract::getAssetName() const {
    return "AgrivoltaicTract";
}

// ════════════════════════════════════════════════════════════════════
//  Dual-Yield: Daily Crop Revenue Offset
// ════════════════════════════════════════════════════════════════════

double AgrivoltaicTract::getDailyFinancialOffset() const {
    // Distribute the annual crop revenue evenly across the year,
    // then scale by the weather-dependent crop factor.
    // Depreciation does NOT affect crop yield — only the solar
    // equipment degrades, not the farmland.
    return (annualCropRevenue_ / DAYS_PER_YEAR) * getCropWeatherFactor();
}

// ════════════════════════════════════════════════════════════════════
//  Private — Weather Multipliers
// ════════════════════════════════════════════════════════════════════

double AgrivoltaicTract::getEnergyWeatherEfficiency() const {
    switch (currentWeatherState_) {
        case WeatherState::Sunny:  return 0.90;   // Good, but spacing reduces capture
        case WeatherState::Cloudy: return 0.35;
        case WeatherState::Windy:  return 0.60;
        case WeatherState::Stormy: return 0.05;
        default:                   return 0.40;
    }
}

double AgrivoltaicTract::getCropWeatherFactor() const {
    switch (currentWeatherState_) {
        case WeatherState::Sunny:  return 1.00;   // Ideal growing conditions
        case WeatherState::Cloudy: return 0.70;   // Reduced photosynthesis
        case WeatherState::Windy:  return 0.80;   // Mild crop stress
        case WeatherState::Stormy: return 0.10;   // Crop damage risk
        default:                   return 0.50;
    }
}
