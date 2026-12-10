# Market Simulator

A C++ program that simulates share prices for seven fictional companies, charts them and prices call options.

## Features

- Simulates 50 trading days of prices using random movements
- Draws all companies on one chart with raylib
- Prices one-year call options with the Black-Scholes formula

## Requirements

- A C++17 compiler
- [raylib](https://www.raylib.com/)

## Build and run

```bash
g++ -std=c++17 main.cpp -o market -lraylib
./market
```

## Usage

| Key | Action |
| --- | --- |
| 1 | View the chart |
| 2 | Price call options |
| 3 | Quit |



## What I learned

Learned how to work with raylib (atleast a bit).
Also learned more about iomanip and static conversion and how to work with the brownian motion formula & Black-Scholes Formula.
Projected took a bit longer because of school and my mini enterprise Mizu.




