#include "Disease.hpp"
#include "Person.hpp"
#include "Population.hpp"
#include <iostream>
#include <random>
#include <vector>
#include <cmath>
#include <tuple>
using std::cout; 

int main(){
  Population test(150);
  Disease flu(0.5f, 5);
  test.vaccinate(50);
  test.randInfection(flu);
  auto [days, immunity] = test.simulate();
  cout << "The simulation ran for " << days << " days\n";
  //cout << "Herd immunity: " << immunity << "\n";
  return 0;
}
