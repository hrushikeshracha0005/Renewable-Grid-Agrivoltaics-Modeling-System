#include "core/GridFactory.h"
#include "models/SolarPanel.h"
#include "models/WindTurbine.h"
#include "models/AgrivoltaicTract.h"
#include <iostream>
#include <stdexcept>

// ════════════════════════════════════════════════════════════════════
//  Factory Method
// ════════════════════════════════════════════════════════════════════

std::vector<std::unique_ptr<IEnergyAsset>>
GridFactory::createGrid(const nlohmann::json& config) {

    std::vector<std::unique_ptr<IEnergyAsset>> grid;

    const auto& assets = config.at("assets");

    // ── Solar Panels ────────────────────────────────────────────────
    if (assets.contains("solarPanels")) {
        const auto& solarConfig  = assets.at("solarPanels");
        int         count        = solarConfig.at("count").get<int>();
        double      capExPerUnit = solarConfig.at("capExPerUnit").get<double>();
        double      opExPerUnit  = solarConfig.at("annualOpExPerUnit").get<double>();
        double      baseYield    = solarConfig.at("dailyBaseYield_kWh").get<double>();

        for (int i = 0; i < count; ++i) {
            grid.push_back(
                std::make_unique<SolarPanel>(capExPerUnit, opExPerUnit, baseYield));
        }
        std::cout << "[FACTORY]   Created " << count << " Solar Panels" << std::endl;
    }

    // ── Wind Turbines ───────────────────────────────────────────────
    if (assets.contains("windTurbines")) {
        const auto& windConfig   = assets.at("windTurbines");
        int         count        = windConfig.at("count").get<int>();
        double      capExPerUnit = windConfig.at("capExPerUnit").get<double>();
        double      opExPerUnit  = windConfig.at("annualOpExPerUnit").get<double>();
        double      baseYield    = windConfig.at("dailyBaseYield_kWh").get<double>();

        for (int i = 0; i < count; ++i) {
            grid.push_back(
                std::make_unique<WindTurbine>(capExPerUnit, opExPerUnit, baseYield));
        }
        std::cout << "[FACTORY]   Created " << count << " Wind Turbines" << std::endl;
    }

    // ── Agrivoltaic Tracts ──────────────────────────────────────────
    if (assets.contains("agrivoltaicTracts")) {
        const auto& agriConfig   = assets.at("agrivoltaicTracts");
        int         count        = agriConfig.at("count").get<int>();
        double      capExPerUnit = agriConfig.at("capExPerUnit").get<double>();
        double      opExPerUnit  = agriConfig.at("annualOpExPerUnit").get<double>();
        double      baseYield    = agriConfig.at("dailyBaseYield_kWh").get<double>();
        double      cropRevenue  = agriConfig.at("annualCropRevenuePerUnit").get<double>();

        for (int i = 0; i < count; ++i) {
            grid.push_back(
                std::make_unique<AgrivoltaicTract>(
                    capExPerUnit, opExPerUnit, baseYield, cropRevenue));
        }
        std::cout << "[FACTORY]   Created " << count << " Agrivoltaic Tracts" << std::endl;
    }

    if (grid.empty()) {
        throw std::runtime_error("GridFactory: No assets defined in configuration.");
    }

    return grid;
}
