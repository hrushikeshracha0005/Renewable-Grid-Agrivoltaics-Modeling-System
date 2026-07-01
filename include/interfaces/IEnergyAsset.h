#pragma once

#include "IWeatherObserver.h"
#include <string>

/**
 * @brief Abstract interface for all energy-producing grid assets.
 *
 * Every asset in the renewable grid (Solar Panel, Wind Turbine,
 * Agrivoltaic Tract) must implement this interface. It inherits
 * from IWeatherObserver so that every asset automatically receives
 * daily weather broadcasts from the WeatherEngine.
 *
 * The interface enforces the Single Responsibility Principle:
 * assets know how to calculate their own yield, cost, and
 * depreciation — nothing else.
 */
class IEnergyAsset : public IWeatherObserver {
public:
    virtual ~IEnergyAsset() = default;

    /**
     * @brief Calculates the energy produced by this asset for one day.
     *
     * The returned value accounts for the asset's base capacity,
     * the current weather efficiency multiplier, and any accumulated
     * depreciation from prior years.
     *
     * @return Daily energy yield in kilowatt-hours (kWh).
     */
    virtual double calculateDailyYield() const = 0;

    /**
     * @brief Returns the one-time capital expenditure for this asset.
     * This cost is incurred at Year 0 and is not discounted.
     * @return CapEx in currency units (USD).
     */
    virtual double getCapEx() const = 0;

    /**
     * @brief Returns the base annual operating expenditure.
     *
     * For standard assets, this is the full maintenance cost.
     * For Agrivoltaic assets, this returns the BASE OpEx before
     * any crop revenue offset (the offset is handled separately
     * via getDailyFinancialOffset).
     *
     * @return Annual OpEx in currency units (USD).
     */
    virtual double getAnnualOpEx() const = 0;

    /**
     * @brief Applies one year of depreciation to the asset.
     *
     * Called once at the end of each simulated year. The standard
     * depreciation rate is 0.5% per year, reducing the asset's
     * efficiency factor multiplicatively.
     */
    virtual void applyDepreciation() = 0;

    /**
     * @brief Returns a human-readable identifier for this asset type.
     * @return The asset type name (e.g., "SolarPanel", "WindTurbine").
     */
    virtual std::string getAssetName() const = 0;

    /**
     * @brief Returns the daily financial offset produced by this asset.
     *
     * For most assets this is zero. For Agrivoltaic tracts, it
     * represents the daily crop revenue generated underneath the
     * solar panels, which offsets operating costs.
     *
     * This method enables dual-yield accounting without requiring
     * dynamic_cast or type-specific handling in the simulation loop.
     *
     * @return Daily financial offset in currency units (USD).
     */
    virtual double getDailyFinancialOffset() const { return 0.0; }
};
