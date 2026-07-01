cmake_minimum_required(VERSION 3.16)
project(AgrivoltaicsSimulator VERSION 1.0.0 LANGUAGES CXX)

# ── C++17 Standard ──────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Include Paths ───────────────────────────────────────────────────
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/third_party)

# ── Source Files ────────────────────────────────────────────────────
set(SOURCES
    src/main.cpp
    src/models/SolarPanel.cpp
    src/models/WindTurbine.cpp
    src/models/AgrivoltaicTract.cpp
    src/core/GridFactory.cpp
    src/core/WeatherEngine.cpp
    src/core/SimulationEngine.cpp
    src/finance/FinancialCalculator.cpp
    src/utils/JsonParser.cpp
)

# ── Executable ──────────────────────────────────────────────────────
add_executable(${PROJECT_NAME} ${SOURCES})

# ── Copy data directory into build tree so the executable can find it
file(COPY ${CMAKE_SOURCE_DIR}/data DESTINATION ${CMAKE_BINARY_DIR})
