#include "utils/JsonParser.h"
#include <fstream>
#include <stdexcept>
#include <iomanip>

// ════════════════════════════════════════════════════════════════════
//  Configuration Loading
// ════════════════════════════════════════════════════════════════════

nlohmann::json JsonParser::loadConfiguration(const std::string& filePath) {
    std::ifstream inputFile(filePath);
    if (!inputFile.is_open()) {
        throw std::runtime_error(
            "JsonParser: Unable to open configuration file: " + filePath);
    }

    nlohmann::json config;
    inputFile >> config;
    return config;
}

// ════════════════════════════════════════════════════════════════════
//  Financial Forecast Output
// ════════════════════════════════════════════════════════════════════

void JsonParser::writeFinancialForecast(const std::string& filePath,
                                        const FinancialForecast& forecast) {
    nlohmann::json output;

    // ── Summary ─────────────────────────────────────────────────────
    output["summary"]["totalCapEx"]              = forecast.totalCapEx;
    output["summary"]["totalDiscountedCosts"]    = forecast.totalDiscountedCosts;
    output["summary"]["totalDiscountedEnergy_kWh"] = forecast.totalDiscountedEnergy_kWh;
    output["summary"]["systemLCOE_perKWh"]       = forecast.systemLCOE;
    output["summary"]["discountRate"]            = forecast.discountRate;
    output["summary"]["simulationYears"]         = forecast.totalYears;

    // ── Grid Composition ────────────────────────────────────────────
    output["gridComposition"]["solarPanels"]       = forecast.solarPanelCount;
    output["gridComposition"]["windTurbines"]      = forecast.windTurbineCount;
    output["gridComposition"]["agrivoltaicTracts"] = forecast.agrivoltaicTractCount;

    // ── Yearly Breakdown ────────────────────────────────────────────
    nlohmann::json yearlyArray = nlohmann::json::array();

    for (const auto& detail : forecast.yearlyBreakdown) {
        nlohmann::json yearEntry;
        yearEntry["year"]                      = detail.year;
        yearEntry["rawOpEx"]                   = detail.rawOpEx;
        yearEntry["cropRevenue"]               = detail.cropRevenue;
        yearEntry["netOpEx"]                   = detail.netOpEx;
        yearEntry["discountedNetOpEx"]         = detail.discountedNetOpEx;
        yearEntry["rawEnergyYield_kWh"]        = detail.rawEnergyYield_kWh;
        yearEntry["discountedEnergyYield_kWh"] = detail.discountedEnergyYield_kWh;
        yearEntry["discountFactor"]            = detail.discountFactor;
        yearlyArray.push_back(yearEntry);
    }

    output["yearlyBreakdown"] = yearlyArray;

    // ── Write to file ───────────────────────────────────────────────
    std::ofstream outputFile(filePath);
    if (!outputFile.is_open()) {
        throw std::runtime_error(
            "JsonParser: Unable to write output file: " + filePath);
    }
    outputFile << std::setw(4) << output << std::endl;
}
