#include "core/SimulationEngine.h"
#include "core/GridFactory.h"
#include "finance/FinancialCalculator.h"
#include "utils/JsonParser.h"

#include <iostream>
#include <iomanip>
#include <string>

// ════════════════════════════════════════════════════════════════════
//  Entry Point
// ════════════════════════════════════════════════════════════════════

int main() {

    std::cout << "\n"
              << "  ====================================================\n"
              << "   Renewable Grid & Agrivoltaics Modeling System\n"
              << "   15-Year Financial Simulation Engine  (C++17)\n"
              << "  ====================================================\n"
              << std::endl;

    try {
        // ── Phase 1: Load configuration ─────────────────────────────
        const std::string inputPath  = "data/grid_setup.json";
        const std::string outputPath = "data/financial_forecast.json";

        std::cout << "[CONFIG] Loading grid configuration from: "
                  << inputPath << std::endl;

        auto config = JsonParser::loadConfiguration(inputPath);

        int    simulationYears = config["simulation"]["years"].get<int>();
        double discountRate    = config["simulation"]["discountRate"].get<double>();

        std::cout << "[CONFIG] Simulation Period : "
                  << simulationYears << " years" << std::endl;
        std::cout << "[CONFIG] Discount Rate     : "
                  << std::fixed << std::setprecision(1)
                  << (discountRate * 100.0) << " %" << std::endl;
        std::cout << std::endl;

        // ── Phase 2: Instantiate grid via Factory ───────────────────
        std::cout << "[FACTORY] Creating grid assets..." << std::endl;
        auto gridAssets = GridFactory::createGrid(config);
        std::cout << "[FACTORY] Total assets online: "
                  << gridAssets.size() << std::endl;
        std::cout << std::endl;

        // ── Phase 3: Run 15-year daily simulation ───────────────────
        std::cout << "[SIM] Beginning " << simulationYears
                  << "-year simulation (" << simulationYears * 365
                  << " days)..." << std::endl;
        std::cout << "  ----------------------------------------------------"
                  << std::endl;

        SimulationEngine engine(std::move(gridAssets),
                                simulationYears, discountRate);
        SimulationResult result = engine.runSimulation();

        std::cout << "  ----------------------------------------------------"
                  << std::endl;
        std::cout << "[SIM] Simulation complete.\n" << std::endl;

        // ── Phase 4: Compute LCOE ───────────────────────────────────
        std::cout << "[FINANCE] Computing Levelized Cost of Energy...\n"
                  << std::endl;

        FinancialForecast forecast =
            FinancialCalculator::calculateLCOE(result);

        std::cout << std::fixed;
        std::cout << "  ====================================================\n";
        std::cout << "   FINANCIAL SUMMARY\n";
        std::cout << "  ====================================================\n";
        std::cout << "   Total CapEx             : $"
                  << std::setprecision(2) << forecast.totalCapEx << "\n";
        std::cout << "   Total Discounted Costs  : $"
                  << std::setprecision(2) << forecast.totalDiscountedCosts << "\n";
        std::cout << "   Total Discounted Energy : "
                  << std::setprecision(2) << forecast.totalDiscountedEnergy_kWh
                  << " kWh\n";
        std::cout << "   System LCOE             : $"
                  << std::setprecision(4) << forecast.systemLCOE
                  << " / kWh\n";
        std::cout << "  ====================================================\n";
        std::cout << std::endl;

        // ── Phase 5: Write output JSON ──────────────────────────────
        JsonParser::writeFinancialForecast(outputPath, forecast);
        std::cout << "[OUTPUT] Financial forecast written to: "
                  << outputPath << std::endl;
        std::cout << "[DONE] Simulation finished successfully.\n" << std::endl;

    } catch (const std::exception& exception) {
        std::cerr << "\n[ERROR] " << exception.what() << std::endl;
        return 1;
    }

    return 0;
}
