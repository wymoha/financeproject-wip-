#include <iostream>
#include <math.h>
#include <string>
#include <vector>
#include "random"



std::random_device rd;
std::mt19937 engine(2);
std::normal_distribution<double> dist(0.0,1.0);

const double dt = 1.0 / 252.0;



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
void simulate(std::vector<Company_structure>& companies , double dt);

int main(){
  

std::vector<Company_structure> companies{
    {"NovaTech Systems", "NVTS", 0.12, 0.35, 145.00},
    {"Greenfield Foods", "GRFD", 0.06, 0.15,  62.50},
    {"Helios Energy",    "HLEN", 0.09, 0.28,  38.75},
};

simulate(companies, dt);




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
    auto shock = calculate_shock(vol,price,dt,Z);
    auto trend = calculate_trend(price,dt,mu);
    
    double buffer_price = shock + trend;
    double final_price = current_price + buffer_price;
    current_price = final_price;
    std::cout << c.ticker << " : " << final_price << "\n";
  }
 }
}