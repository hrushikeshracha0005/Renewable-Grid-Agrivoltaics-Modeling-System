#include "models/WindTurbine.h"

// ════════════════════════════════════════════════════════════════════
//  Construction
// ════════════════════════════════════════════════════════════════════

WindTurbine::WindTurbine(double capEx, double annualOpEx, double dailyBaseYield)
    : capitalExpenditure_(capEx)
    , annualOperatingExpenditure_(annualOpEx)
    , dailyBaseYield_kWh_(dailyBaseYield)
    , efficiencyFactor_(1.0)
    , currentWeatherState_(WeatherState::Windy)
{
}

// ════════════════════════════════════════════════════════════════════
//  IWeatherObserver
// ════════════════════════════════════════════════════════════════════

void WindTurbine::onWeatherUpdate(WeatherState newState) {
    currentWeatherState_ = newState;
}

// ════════════════════════════════════════════════════════════════════
//  IEnergyAsset
// ════════════════════════════════════════════════════════════════════

double WindTurbine::calculateDailyYield() const {
    return dailyBaseYield_kWh_ * getWeatherEfficiency() * efficiencyFactor_;
}

double WindTurbine::getCapEx() const {
    return capitalExpenditure_;
}

double WindTurbine::getAnnualOpEx() const {
    return annualOperatingExpenditure_;
}

void WindTurbine::applyDepreciation() {
    efficiencyFactor_ *= (1.0 - DEPRECIATION_RATE);
}

std::string WindTurbine::getAssetName() const {
    return "WindTurbine";
}

// ════════════════════════════════════════════════════════════════════
//  Private helpers
// ════════════════════════════════════════════════════════════════════

double WindTurbine::getWeatherEfficiency() const {
    switch (currentWeatherState_) {
        case WeatherState::Windy:  return 1.00;   // Optimal wind speed
        case WeatherState::Cloudy: return 0.50;   // Moderate gusts
        case WeatherState::Sunny:  return 0.30;   // Calm, light breeze
        case WeatherState::Stormy: return 0.20;   // Curtailed for safety
        default:                   return 0.50;
    }
}
