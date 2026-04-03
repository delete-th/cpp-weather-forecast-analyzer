# cpp-weather-forecast-analyzer

A menu-driven CLI application in C++ that reads and processes city weather data to produce cloud/pressure indices, LMH classifications, rain probability forecasts, and summary reports.

## Features

- Reads city location and weather data from input files
- Displays city locations on a coordinate grid
- Computes and classifies **cloud coverage index** (Low / Medium / High)
- Computes and classifies **atmospheric pressure index** (Low / Medium / High)
- Calculates **rain probability** per city
- Generates a **weather summary report** with temperature conversion (Celsius / Fahrenheit)
- Input validation and error handling for all menu interactions

## Concepts Demonstrated

- Structs and dynamic memory management
- File I/O with `fstream`
- Modular design with header/source file separation
- Menu-driven CLI with input validation

## Build & Run

```bash
g++ -std=c++11 main.cpp functions.cpp -o weather_analyzer
./weather_analyzer
```

## File Structure

```
├── main.cpp          # Entry point and menu loop
├── functions.h       # Function declarations
├── functions.cpp     # Function definitions
└── structs.h         # Struct definitions (city, forecast, grid, etc.)
```
