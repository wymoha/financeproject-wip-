#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <raylib.h>
#include <string>
#include <utility>
#include <vector>

// math
const double dt = 1.0 / 252.0;
std::mt19937 engine(2);
std::normal_distribution<double> dist(0.0, 1.0);
// window h & w

const int W = 900, H = 600;
// colours
const Color NIGHT = {10, 11, 14, 255};
const Color PAPER = {221, 214, 202, 255};
const Color AMBER = {217, 162, 74, 255};
const Color FOG = {138, 143, 152, 255};
const Color GRID = {221, 214, 202, 25};
const Color CLAY = {201, 116, 93, 255};
const Color SAGE = {143, 174, 139, 255};
const Color STEEL = {111, 151, 184, 255};
const Color DUSK = {161, 139, 181, 255};

class Company_structure {
public:
  std::string company_name;
  std::string ticker;
  double mu;
  double sigma;
  double startingprice;
  std::vector<double> prices;

  Company_structure(std::string Company_name, std::string Company_Ticker,
                    double mU, double Volatility, double Startingprice)

      : company_name(std::move(Company_name)),
        ticker(std::move(Company_Ticker)), mu(mU), sigma(Volatility),
        startingprice(Startingprice) {}
};

// function prototypes
Vector2 to_pixel(int day, double price, int n, double lo, double hi);
void create_window(std::vector<Company_structure> companies);
double calculate_trend(double startingprice, double dt, double mu);
double calculate_shock(double vol, double startingprice, double dt, double Z);
double N(double x);
double black_scholes(double K, double S, double time, double r, double vol);
void simulate(std::vector<Company_structure> &companies, double dt);
void ask_strike(const std::vector<Company_structure> &companies);

int main() {

  std::vector<Company_structure> companies{
      {"NovaTech Systems", "NVTS", 0.12, 0.35, 145.00},
      {"Greenfield Foods", "GRFD", 0.06, 0.15, 62.50},
      {"Helios Energy", "HLEN", 0.12, 0.28, 38.75},
      {"Meridian Pharma", "MRDP", 0.09, 0.22, 210.00},
      {"Ironvale Mining", "IRVM", 0.05, 0.40, 95.00},
      {"Quillon Bank", "QLNB", 0.07, 0.18, 118.00},
      {"Tidewater Shipping", "TDWS", 0.04, 0.25, 27.50},
  };

  simulate(companies, dt);
  int choice = 0;
  while (choice != 3) {
    std::cout << "View Chart (1), View Stock Options (2), Quit (3) << ";

    if (!(std::cin >> choice)) {
      if (std::cin.eof()) {
        break;
      }
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    }

    if (choice == 1) {
      std::cout << "Displaying Chart" << "\n";
      create_window(companies);
    } else if (choice == 2) {
      std::cout << "Prompting Stock option" << "\n";
      ask_strike(companies);
    }
  }

  return 0;
}

double calculate_trend(double startingprice, double dt, double mu) {
  double trend = mu * startingprice * dt;
  return trend;
}

double calculate_shock(double vol, double startingprice, double dt, double Z) {
  double shock = vol * startingprice * std::sqrt(dt) * Z;
  return shock;
}

void simulate(std::vector<Company_structure> &companies, double dt) {

  for (auto &c : companies) {
    double price = c.startingprice;
    double mu = c.mu;
    double vol = c.sigma;
    double current_price = price;
    for (size_t days = 0; days < 50; days++) {
      float Z = dist(engine);
      auto shock = calculate_shock(vol, current_price, dt, Z);
      auto trend = calculate_trend(current_price, dt, mu);

      double buffer_price = shock + trend;
      double final_price = current_price + buffer_price;
      current_price = final_price;
      c.prices.push_back(final_price);
    }
  }
}

double black_scholes(double K, double S, double time, double r, double vol) {
  double option;
  double d1 = (std::log(S / K) + (r + 0.50 * std::pow(vol, 2)) * time) /
              (vol * std::sqrt(time));
  double d2 = d1 - vol * std::sqrt(time);
  option = S * N(d1) - K * std::exp(-r * time) * N(d2);
  return option;
}

double N(double x) { return 0.5 * std::erfc((-x / std::sqrt(2.0))); }

void create_window(std::vector<Company_structure> companies) {

  SetConfigFlags(FLAG_MSAA_4X_HINT);
  InitWindow(W, H, "Stock prices");
  SetTargetFPS(60);
  double hi = -std::numeric_limits<double>::infinity();
  double lo = std::numeric_limits<double>::infinity();

  for (auto &c : companies) {

    for (size_t i = 0; i < c.prices.size(); i++) {

      if (c.prices[i] < lo) {
        lo = c.prices[i];
      }
      if (c.prices[i] > hi) {
        hi = c.prices[i];
      }
    }
  }

  double margin = 10;
  lo = lo - margin;
  hi = hi + margin;

  const std::vector<Color> colours = {AMBER, PAPER, FOG, CLAY,
                                      SAGE,  STEEL, DUSK};
  int n = companies[0].prices.size();

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(NIGHT);

    DrawText("Simulated share prices", 80, 24, 20, PAPER);
    DrawText("shared price scale", 80, 50, 12, FOG);

    for (double p = std::ceil(lo / 50) * 50; p <= hi; p += 50) {
      int y = (int)to_pixel(0, p, n, lo, hi).y;
      DrawLine(80, y, 820, y, GRID);
      const char *label = TextFormat("%.0f", p);
      DrawText(label, 72 - MeasureText(label, 12), y - 6, 12, FOG);
    }

    for (int day = 0; day < n; day += 10) {
      int x = (int)to_pixel(day, lo, n, lo, hi).x;
      DrawText(TextFormat("%d", day), x - 4, 528, 12, FOG);
    }
    DrawText("day", 450 - MeasureText("day", 12) / 2, 550, 12, FOG);

    DrawLine(80, 520, 820, 520, FOG);
    DrawLine(80, 520, 80, 80, FOG);

    for (size_t k = 0; k < companies.size(); k++) {
      auto &prices = companies[k].prices;
      Color col = colours[k % colours.size()];

      for (int i = 1; i < n; i++) {
        Vector2 a = to_pixel(i - 1, prices[i - 1], n, lo, hi);
        Vector2 b = to_pixel(i, prices[i], n, lo, hi);
        DrawLineEx(a, b, 2.0f, col);
      }
      Vector2 end = to_pixel(n - 1, prices[n - 1], n, lo, hi);
      DrawText(companies[k].ticker.c_str(), (int)end.x + 8, (int)end.y - 7, 14,
               col);
    }
    EndDrawing();
  }
  CloseWindow();
}

Vector2 to_pixel(int day, double price, int n, double lo, double hi) {
  double fraction = (price - lo) / (hi - lo);
  double stretched = fraction * 440;
  float y = 520 - stretched;
  float gap = 740.0f / (n - 1);
  float x = 80 + day * gap;
  return {x, y};
}

void ask_strike(const std::vector<Company_structure> &companies) {
  const double r = 0.025;
  const double T = 1.0;

  for (const auto &c : companies) {
    const double S = c.prices.back();

    std::cout << "--------------------------------------------\n"
              << "Company: " << c.ticker << '\n'
              << "Current price: " << std::fixed << std::setprecision(2) << S
              << '\n'
              << "Would you like to set a strike? (y/n): ";

    char choice;
    if (!(std::cin >> choice))
      return;
    if (std::tolower(static_cast<unsigned char>(choice)) != 'y')
      continue;

    double K;
    std::cout << "Strike (above 0): ";
    while (!(std::cin >> K) || K <= 0) {
      if (std::cin.eof())
        return;
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Enter a number above 0: ";
    }

    const double option = black_scholes(K, S, T, r, c.sigma);
    std::cout << "Call option price: " << option << '\n';
  }
}