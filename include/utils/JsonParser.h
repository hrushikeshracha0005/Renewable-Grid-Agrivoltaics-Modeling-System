#pragma once

#include "finance/FinancialCalculator.h"
#include <nlohmann/json.hpp>
#include <string>

/**
 * @brief Utility class for JSON file I/O.
 *
 * Handles reading the grid_setup.json configuration and writing
 * the financial_forecast.json output. Uses nlohmann/json as the
 * sole external dependency.
 */
class JsonParser {
public:
    /**
     * @brief Loads and parses a JSON configuration file.
     * @param filePath Relative or absolute path to the JSON file.
     * @return A parsed nlohmann::json object.
     * @throws std::runtime_error if the file cannot be opened or parsed.
     */
    static nlohmann::json loadConfiguration(const std::string& filePath);

    /**
     * @brief Serialises a FinancialForecast to a JSON file.
     * @param filePath  Relative or absolute path for the output file.
     * @param forecast  The computed financial forecast to write.
     * @throws std::runtime_error if the file cannot be written.
     */
    static void writeFinancialForecast(const std::string& filePath,
                                       const FinancialForecast& forecast);
};
