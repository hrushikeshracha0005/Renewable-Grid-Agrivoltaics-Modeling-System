#include "finance/FinancialCalculator.h"
#include <cmath>

// ════════════════════════════════════════════════════════════════════
//  LCOE Computation with Time Value of Money
// ════════════════════════════════════════════════════════════════════

FinancialForecast
FinancialCalculator::calculateLCOE(const SimulationResult& simulationData) {

    FinancialForecast forecast;
    forecast.totalCapEx           = simulationData.totalCapEx;
    forecast.discountRate         = simulationData.discountRate;
    forecast.totalYears           = simulationData.simulationYears;
    forecast.solarPanelCount      = simulationData.solarPanelCount;
    forecast.windTurbineCount     = simulationData.windTurbineCount;
    forecast.agrivoltaicTractCount = simulationData.agrivoltaicTractCount;
    forecast.yearlyBreakdown.reserve(simulationData.simulationYears);

    double sumDiscountedCosts  = 0.0;
    double sumDiscountedEnergy = 0.0;
    const double discountRate  = simulationData.discountRate;

    for (const auto& yearData : simulationData.annualResults) {

        int    year           = yearData.year;
        double rawOpEx        = yearData.totalBaseOpEx;
        double cropRevenue    = yearData.totalCropRevenue;
        double netOpEx        = rawOpEx - cropRevenue;
        double rawEnergy      = yearData.totalEnergyYield_kWh;

        // Discount factor:  1 / (1 + r)^t
        double discountFactor = 1.0 / std::pow(1.0 + discountRate, year);

        double discountedNetOpEx = netOpEx * discountFactor;
        double discountedEnergy  = rawEnergy * discountFactor;

        sumDiscountedCosts  += discountedNetOpEx;
        sumDiscountedEnergy += discountedEnergy;

        // ── Per-year detail record ──────────────────────────────────
        AnnualFinancialDetail detail;
        detail.year                      = year;
        detail.rawOpEx                   = rawOpEx;
        detail.cropRevenue               = cropRevenue;
        detail.netOpEx                   = netOpEx;
        detail.discountedNetOpEx         = discountedNetOpEx;
        detail.rawEnergyYield_kWh        = rawEnergy;
        detail.discountedEnergyYield_kWh = discountedEnergy;
        detail.discountFactor            = discountFactor;

        forecast.yearlyBreakdown.push_back(detail);
    }

    // ── LCOE formula ────────────────────────────────────────────────
    //
    //           CapEx + Σ (Net_OpEx_t / (1+r)^t)
    //   LCOE = ───────────────────────────────────
    //               Σ (Energy_t / (1+r)^t)
    //
    forecast.totalDiscountedCosts      = simulationData.totalCapEx + sumDiscountedCosts;
    forecast.totalDiscountedEnergy_kWh = sumDiscountedEnergy;

    if (sumDiscountedEnergy > 0.0) {
        forecast.systemLCOE = forecast.totalDiscountedCosts / sumDiscountedEnergy;
    } else {
        forecast.systemLCOE = 0.0;   // Guard against division by zero
    }

    return forecast;
}
