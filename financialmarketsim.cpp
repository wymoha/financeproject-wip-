#include <iostream>
#include <math.h>
#include <string>
#include <vector>
#include "random"
#include <raylib.h>


const double e = 2.718281828459045;
std::random_device rd;
std::mt19937 engine(2);
std::normal_distribution<double> dist(0.0,1.0);

const double dt = 1.0 / 252.0;
const int W = 900, H = 600;
//colours
const Color NIGHT = {10,11,14,255};
const Color PAPER = {221,214,202,255};
const Color AMBER = {217,162,74,255};

 
class Company_structure {
public:
  std::string company_name;
  std::string ticker;
  double mu;
  double sigma;
  double startingprice;

  Company_structure(std::string Company_name, std::string Company_Ticker,
                  double mU, double Volatility, double Startingprice)

    : company_name(std::move(Company_name)),
      ticker(std::move(Company_Ticker)),
      mu(mU),
      sigma(Volatility),
      startingprice(Startingprice) {}
};
double calculate_trend(double startingprice, double dt);
double calculate_shock(double vol, double startingprice, double dt, double Z);
double N(double x);
double black_scholes(double K, double s, int time, double r, double vol);

void simulate(std::vector<Company_structure>& companies , double dt);

int main(){
  
InitWindow(W, H, "Stock Market sim lol");
SetTargetFPS(60);

while (!WindowShouldClose()) {

  BeginDrawing();
  ClearBackground(NIGHT); 
  DrawText("Call price vs stock price", 20, 30, 15, PAPER);
  // x-axis: along the bottom of the plot area, left → right
DrawLine(80, 520, 820, 520, PAPER);

// y-axis: up the left side, bottom → top
DrawLine(80, 520, 80, 80, PAPER);

// a diagonal: bottom-left → top-right
DrawLine(80, 520, 820, 80, AMBER);

// a flat line halfway up
DrawLine(80, 300, 820, 300, GRAY);
  EndDrawing();
  
}

std::vector<Company_structure> companies{
    {"NovaTech Systems", "NVTS", 0.12, 0.35, 145.00},
    {"Greenfield Foods", "GRFD", 0.06, 0.15,  62.50},
    {"Helios Energy",    "HLEN", 0.12, 0.28,  38.75},
};



  return 0;};

double calculate_trend(double startingprice, double dt, double mu){
  double trend = mu*startingprice*dt;
  return trend;
}

double calculate_shock(double vol, double startingprice, double dt, double Z){
double shock = vol*startingprice* std::sqrt(dt)*Z;
return shock;
}

void simulate(std::vector<Company_structure>& companies, double dt){
  
  for ( auto& c: companies)
   {
    double price = c.startingprice;
    double mu = c.mu;
    double vol = c.sigma;
    double current_price = price;
  for (size_t days = 0; days < 250; days++) 
  {
    float Z = dist(engine);
    auto shock = calculate_shock(vol,current_price,dt,Z);
    auto trend = calculate_trend(current_price,dt,mu);
    
    double buffer_price = shock + trend;
    double final_price = current_price + buffer_price;
    current_price = final_price;
    std::cout << c.ticker << " : " << final_price << "\n";
  }
 }
}


double black_scholes(double K, double S, int time, double r, double vol){
  double option;
  double d1 = std::log(S/K) + (r+0.50*pow(vol,2)) / vol*sqrt(time);
  double d2 = d1 - vol*sqrt(time);
  option = S * N(d1) - K*std::exp(-r*time) * N(d2);
  return option;  
}

double N(double x){
  return 0.5 * std::erfc((-x / std::sqrt(2.0)));
}



