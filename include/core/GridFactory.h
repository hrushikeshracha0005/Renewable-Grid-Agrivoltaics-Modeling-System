#pragma once

#include "interfaces/IEnergyAsset.h"
#include <nlohmann/json.hpp>
#include <vector>
#include <memory>

/**
 * @brief Factory that instantiates grid assets from a JSON configuration.
 *
 * Reads the "assets" section of the config and creates the specified
 * number of SolarPanel, WindTurbine, and AgrivoltaicTract objects.
 * All assets are returned as unique_ptr<IEnergyAsset> for polymorphic
 * ownership by the SimulationEngine.
 *
 * This is the Factory design pattern — the caller never needs to
 * know the concrete types being constructed.
 */
class GridFactory {
public:
    /**
     * @brief Creates a complete grid of energy assets from JSON config.
     * @param config Parsed JSON containing the "assets" object.
     * @return A vector of polymorphic asset pointers.
     */
    static std::vector<std::unique_ptr<IEnergyAsset>>
    createGrid(const nlohmann::json& config);
};
