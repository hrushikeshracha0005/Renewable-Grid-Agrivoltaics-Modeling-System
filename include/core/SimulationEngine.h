#pragma once

#include "interfaces/IEnergyAsset.h"
#include "core/WeatherEngine.h"
#include <vector>
#include <memory>
#include <string>

/**
 * @brief Aggregated results for one simulated year.
 */
struct AnnualResult {
    int    year;                      ///< Year index (1-based)
    double totalEnergyYield_kWh;     ///< Sum of daily yields across all assets
    double totalBaseOpEx;            ///< Sum of every asset's base annual OpEx
    double totalCropRevenue;         ///< Sum of daily crop-revenue offsets
};

/**
 * @brief Complete output of a multi-year simulation run.
 */
struct SimulationResult {
    double totalCapEx;               ///< One-time capital cost of the entire grid
    int    simulationYears;          ///< Number of years simulated
    double discountRate;             ///< Annual discount rate (e.g. 0.08)
    int    solarPanelCount;
    int    windTurbineCount;
    int    agrivoltaicTractCount;
    std::vector<AnnualResult> annualResults;
};

/**
 * @brief Core simulation engine — runs the 15-year daily loop.
 *
 * Owns all grid assets and the WeatherEngine. For each simulated
 * day it generates weather, broadcasts it to assets, and accumulates
 * yield and cost data. At the end of each year it applies depreciation.
 *
 * The engine does NOT compute LCOE — that responsibility belongs
 * to the FinancialCalculator (Single Responsibility Principle).
 */
class SimulationEngine {
public:
    /**
     * @param assets          Polymorphic grid assets (ownership transferred in).
     * @param simulationYears Number of years to simulate.
     * @param discountRate    Annual discount rate (stored for metadata only).
     */
    SimulationEngine(std::vector<std::unique_ptr<IEnergyAsset>> assets,
                     int simulationYears,
                     double discountRate);

    /**
     * @brief Executes the full simulation and returns aggregated results.
     * @return A SimulationResult containing CapEx and per-year data.
     */
    SimulationResult runSimulation();

private:
    std::vector<std::unique_ptr<IEnergyAsset>> gridAssets_;
    WeatherEngine  weatherEngine_;
    int            simulationYears_;
    double         discountRate_;

    static constexpr int DAYS_PER_YEAR = 365;
};
