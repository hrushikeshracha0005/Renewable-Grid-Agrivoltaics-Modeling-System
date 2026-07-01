#include "core/WeatherEngine.h"

// ════════════════════════════════════════════════════════════════════
//  Construction
// ════════════════════════════════════════════════════════════════════

WeatherEngine::WeatherEngine()
    : currentState_(WeatherState::Sunny)
    , randomGenerator_(std::random_device{}())
    , weatherDistribution_({
          40,   // Sunny  – 40 %
          25,   // Cloudy – 25 %
          15,   // Stormy – 15 %
          20    // Windy  – 20 %
      })
{
}

// ════════════════════════════════════════════════════════════════════
//  Observer Management
// ════════════════════════════════════════════════════════════════════

void WeatherEngine::registerObserver(IWeatherObserver* observer) {
    if (observer != nullptr) {
        observers_.push_back(observer);
    }
}

// ════════════════════════════════════════════════════════════════════
//  Weather Generation & Broadcast
// ════════════════════════════════════════════════════════════════════

void WeatherEngine::generateAndBroadcastWeather() {
    // Generate a random weather state using the discrete distribution.
    // The distribution indices map to the WeatherState enum values:
    //   0 → Sunny,  1 → Cloudy,  2 → Stormy,  3 → Windy
    int weatherIndex = weatherDistribution_(randomGenerator_);
    currentState_ = static_cast<WeatherState>(weatherIndex);

    // Notify every registered observer of the new weather.
    for (auto* observer : observers_) {
        observer->onWeatherUpdate(currentState_);
    }
}

WeatherState WeatherEngine::getCurrentWeather() const {
    return currentState_;
}
