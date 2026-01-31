#include "Disease.hpp"
#include "Person.hpp"
#include "Population.hpp"
#include <iostream>
#include <vector>
#include <random>
using std::cout, std::vector;

#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

TEST_CASE("49.2 - 100% transmittable disease"){
  Person p; 
  Disease one(1.f);
  p.contact(one); 
  REQUIRE(p.is_infected());
}

TEST_CASE("49.2 - uninfected"){
  Person p1;
  p1.get_vaccinated();
  Disease one(1.f); //100% transmittable disease
  p1.contact(one);
  REQUIRE(p1.is_infected() == false);
  Person p2;
  p2.get_recovered();
  p2.contact(one);
  REQUIRE(p2.is_infected() == false);
}

TEST_CASE("49.2.2"){
  Person sick;
  Person other;
  sick.contact(Disease(1.f, 5));
  other.contact(sick);
  REQUIRE(other.is_infected());
}

TEST_CASE("49.2.3.1"){
  Population testpop(8,9);
  REQUIRE(testpop.healthyPopulation()==(testpop.numRows() * testpop.numCols()));
  testpop.vaccinate(100);
  REQUIRE(testpop.vaccinatedPopulation()==(testpop.numRows() * testpop.numCols()));
  Population testpop2(6,7);
  testpop2.random_infection((Disease(1.f,5)));
  for (int i = 0; i < testpop2.duration(); i++){
    testpop2.one_more_day();
  }
  testpop2.random_infection((Disease(1.f)));
  REQUIRE(testpop2.healthyPopulation() == (testpop2.numRows() * testpop2.numCols()-1));
}

TEST_CASE("49.3.1.1"){
  Population onePop(10);
  onePop.random_infection((Disease(0.5f, 6)));
  int numInfected = onePop.infectedPopulation();
  for (int i = 0; i < onePop.numSickDays(); i++){
    REQUIRE(onePop.infectedPopulation() == numInfected);
    REQUIRE((onePop.healthyPopulation() + onePop.infectedPopulation()) == (onePop.numRows() * onePop.numRows()));
  }
}
  
