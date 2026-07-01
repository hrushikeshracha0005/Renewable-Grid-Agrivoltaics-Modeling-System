#pragma once

#include <string>

/**
 * @brief Enumerates the possible daily weather conditions.
 * The WeatherEngine generates one of these states each simulated day,
 * and broadcasts it to all registered IWeatherObserver instances.
 */
enum class WeatherState {
    Sunny,
    Cloudy,
    Stormy,
    Windy
};

/**
 * @brief Utility: converts a WeatherState enum value to its string name.
 * @param state The weather state to convert.
 * @return A human-readable string representation.
 */
inline std::string weatherStateToString(WeatherState state) {
    switch (state) {
        case WeatherState::Sunny:  return "Sunny";
        case WeatherState::Cloudy: return "Cloudy";
        case WeatherState::Stormy: return "Stormy";
        case WeatherState::Windy:  return "Windy";
        default:                   return "Unknown";
    }
}

/**
 * @brief Observer interface for receiving daily weather broadcasts.
 *
 * Any class that needs to react to changes in daily weather must
 * implement this interface and register with the WeatherEngine.
 * This is the "Observer" half of the Observer design pattern.
 */
class IWeatherObserver {
public:
    virtual ~IWeatherObserver() = default;

    /**
     * @brief Called by the WeatherEngine each simulated day.
     * @param newState The weather condition for the current day.
     */
    virtual void onWeatherUpdate(WeatherState newState) = 0;
};
