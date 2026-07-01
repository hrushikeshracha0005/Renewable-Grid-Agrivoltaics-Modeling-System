#include "models/SolarPanel.h"

// ════════════════════════════════════════════════════════════════════
//  Construction
// ════════════════════════════════════════════════════════════════════

SolarPanel::SolarPanel(double capEx, double annualOpEx, double dailyBaseYield)
    : capitalExpenditure_(capEx)
    , annualOperatingExpenditure_(annualOpEx)
    , dailyBaseYield_kWh_(dailyBaseYield)
    , efficiencyFactor_(1.0)
    , currentWeatherState_(WeatherState::Sunny)
{
}

// ════════════════════════════════════════════════════════════════════
//  IWeatherObserver
// ════════════════════════════════════════════════════════════════════

void SolarPanel::onWeatherUpdate(WeatherState newState) {
    currentWeatherState_ = newState;
}

// ════════════════════════════════════════════════════════════════════
//  IEnergyAsset
// ════════════════════════════════════════════════════════════════════

double SolarPanel::calculateDailyYield() const {
    return dailyBaseYield_kWh_ * getWeatherEfficiency() * efficiencyFactor_;
}

double SolarPanel::getCapEx() const {
    return capitalExpenditure_;
}

double SolarPanel::getAnnualOpEx() const {
    return annualOperatingExpenditure_;
}

void SolarPanel::applyDepreciation() {
    efficiencyFactor_ *= (1.0 - DEPRECIATION_RATE);
}

std::string SolarPanel::getAssetName() const {
    return "SolarPanel";
}

// ════════════════════════════════════════════════════════════════════
//  Private helpers
// ════════════════════════════════════════════════════════════════════

double SolarPanel::getWeatherEfficiency() const {
    switch (currentWeatherState_) {
        case WeatherState::Sunny:  return 1.00;
        case WeatherState::Cloudy: return 0.40;
        case WeatherState::Windy:  return 0.70;
        case WeatherState::Stormy: return 0.10;
        default:                   return 0.50;
    }
}
