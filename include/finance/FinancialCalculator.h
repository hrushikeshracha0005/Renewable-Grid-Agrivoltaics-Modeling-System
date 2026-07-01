#pragma once

#include "core/SimulationEngine.h"
#include <vector>
#include <string>

/**
 * @brief Financial detail for a single simulated year.
 */
struct AnnualFinancialDetail {
    int    year;
    double rawOpEx;                    ///< Base OpEx before crop offset
    double cropRevenue;                ///< Crop-revenue offset (0 for non-agrivoltaic)
    double netOpEx;                    ///< rawOpEx − cropRevenue
    double discountedNetOpEx;          ///< netOpEx / (1+r)^t
    double rawEnergyYield_kWh;
    double discountedEnergyYield_kWh;  ///< yield / (1+r)^t
    double discountFactor;             ///< 1 / (1+r)^t
};

/**
 * @brief Complete financial forecast produced by the LCOE calculation.
 */
struct FinancialForecast {
    double totalCapEx;
    double totalDiscountedCosts;       ///< CapEx + Σ discounted net OpEx
    double totalDiscountedEnergy_kWh;  ///< Σ discounted annual energy
    double systemLCOE;                 ///< Discounted costs / discounted energy
    double discountRate;
    int    totalYears;
    int    solarPanelCount;
    int    windTurbineCount;
    int    agrivoltaicTractCount;
    std::vector<AnnualFinancialDetail> yearlyBreakdown;
};

/**
 * @brief Standalone financial calculator — computes the System LCOE.
 *
 * Applies the Time Value of Money to the raw simulation results:
 *   LCOE = (CapEx + Σ OpEx_t / (1+r)^t) / Σ Energy_t / (1+r)^t
 *
 * This class has NO knowledge of weather, assets, or simulation
 * mechanics — it works strictly with the SimulationResult data
 * (Single Responsibility Principle).
 */
class FinancialCalculator {
public:
    /**
     * @brief Computes the full financial forecast from raw simulation data.
     * @param simulationData Output of SimulationEngine::runSimulation().
     * @return A FinancialForecast containing LCOE and yearly breakdown.
     */
    static FinancialForecast calculateLCOE(const SimulationResult& simulationData);
};
