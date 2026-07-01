#pragma once

#include "interfaces/IWeatherObserver.h"
#include <vector>
#include <random>

/**
 * @brief Central weather simulation engine (Observer-pattern publisher).
 *
 * Generates a random daily WeatherState and broadcasts it to every
 * registered observer. Uses a discrete probability distribution:
 *   Sunny  – 40 %
 *   Cloudy – 25 %
 *   Windy  – 20 %
 *   Stormy – 15 %
 *
 * Observers are stored as non-owning raw pointers because the
 * SimulationEngine (the owner) guarantees their lifetime exceeds
 * that of this engine.
 */
class WeatherEngine {
public:
    WeatherEngine();

    /**
     * @brief Registers an observer to receive daily weather updates.
     * @param observer Non-owning pointer to the observer (must outlive this engine).
     */
    void registerObserver(IWeatherObserver* observer);

    /**
     * @brief Generates a new random weather state and notifies all observers.
     */
    void generateAndBroadcastWeather();

    /**
     * @brief Returns the most recently generated weather state.
     */
    WeatherState getCurrentWeather() const;

private:
    std::vector<IWeatherObserver*> observers_;
    WeatherState                   currentState_;
    std::mt19937                   randomGenerator_;
    std::discrete_distribution<int> weatherDistribution_;
};
