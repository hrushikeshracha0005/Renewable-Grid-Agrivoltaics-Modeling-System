#include "core/SimulationEngine.h"
#include <iostream>
#include <iomanip>

// ════════════════════════════════════════════════════════════════════
//  Construction
// ════════════════════════════════════════════════════════════════════

SimulationEngine::SimulationEngine(
    std::vector<std::unique_ptr<IEnergyAsset>> assets,
    int simulationYears,
    double discountRate)
    : gridAssets_(std::move(assets))
    , weatherEngine_()
    , simulationYears_(simulationYears)
    , discountRate_(discountRate)
{
    // Register every grid asset as a weather observer.
    for (const auto& asset : gridAssets_) {
        weatherEngine_.registerObserver(asset.get());
    }
}

// ════════════════════════════════════════════════════════════════════
//  Core Simulation Loop
// ════════════════════════════════════════════════════════════════════

SimulationResult SimulationEngine::runSimulation() {

    // ── Count assets by type ────────────────────────────────────────
    int solarCount       = 0;
    int windCount        = 0;
    int agrivoltaicCount = 0;

    double totalCapEx = 0.0;

    for (const auto& asset : gridAssets_) {
        totalCapEx += asset->getCapEx();

        const std::string name = asset->getAssetName();
        if (name == "SolarPanel")        ++solarCount;
        else if (name == "WindTurbine")   ++windCount;
        else if (name == "AgrivoltaicTract") ++agrivoltaicCount;
    }

    // ── Prepare result container ────────────────────────────────────
    SimulationResult result;
    result.totalCapEx           = totalCapEx;
    result.simulationYears      = simulationYears_;
    result.discountRate         = discountRate_;
    result.solarPanelCount      = solarCount;
    result.windTurbineCount     = windCount;
    result.agrivoltaicTractCount = agrivoltaicCount;
    result.annualResults.reserve(simulationYears_);

    // ── Year Loop ───────────────────────────────────────────────────
    for (int year = 1; year <= simulationYears_; ++year) {

        double annualEnergyYield = 0.0;
        double annualCropRevenue = 0.0;

        // ── Day Loop (365 days per year) ────────────────────────────
        for (int day = 1; day <= DAYS_PER_YEAR; ++day) {

            // Generate weather and broadcast to all assets.
            weatherEngine_.generateAndBroadcastWeather();

            // Accumulate daily yields from every asset.
            for (const auto& asset : gridAssets_) {
                annualEnergyYield += asset->calculateDailyYield();
                annualCropRevenue += asset->getDailyFinancialOffset();
            }
        }

        // ── Compute base annual OpEx (sum of all assets) ────────────
        double annualBaseOpEx = 0.0;
        for (const auto& asset : gridAssets_) {
            annualBaseOpEx += asset->getAnnualOpEx();
        }

        // ── Store this year's result ────────────────────────────────
        AnnualResult yearData;
        yearData.year                = year;
        yearData.totalEnergyYield_kWh = annualEnergyYield;
        yearData.totalBaseOpEx       = annualBaseOpEx;
        yearData.totalCropRevenue    = annualCropRevenue;
        result.annualResults.push_back(yearData);

        // ── Console progress ────────────────────────────────────────
        double netOpEx = annualBaseOpEx - annualCropRevenue;
        std::cout << std::fixed << std::setprecision(2)
                  << "  [Year " << std::setw(2) << year << "/" << simulationYears_ << "]  "
                  << "Energy: " << std::setw(12) << annualEnergyYield << " kWh  |  "
                  << "Net OpEx: $" << std::setw(12) << netOpEx << "  |  "
                  << "Crop Rev: $" << std::setw(10) << annualCropRevenue
                  << std::endl;

        // ── Apply depreciation at end of year ───────────────────────
        for (const auto& asset : gridAssets_) {
            asset->applyDepreciation();
        }
    }

    return result;
}
