#pragma once
#include "Random.hpp"
#include "Disease.hpp"
#include "Person.hpp"
#include <iostream>
#include <random>
#include <vector>
#include <tuple>
using std::vector, std::tuple;

class Population{
private:
  int rows, cols;
  vector<vector<Person>> grid; //2D array of Person objects
  vector<vector<int>> susceptibleList; //constantly updated array of people who are susceptible to being infected
  int dayCount = 0;
  int contactCount = 0; //how many people an infected person comes into contact with per day (used for the SIR model)
  Disease* sickness = nullptr;
public:
  void initializeGrid(int rows, int cols); 
  Population(int size);
  Population(int rows, int cols);
 
  Person& operator()(int i, int j);
  void removeSusceptible(int i, int j);
  void vaccinate(float vaccination_rate);
  void random_infection(Disease d);
  int duration();
  void display();
  void one_more_day();
  void one_more_day(float prob);
  void duration_over();
  int numRows();
  int numCols();
  int numSickDays();
  int popDays();
  int healthyPopulation(); //gives the number of healthy (uninfected) people in the population
  int infectedPopulation();
  int recoveredPopulation();
  int vaccinatedPopulation();
  int susceptiblePopulation();
  void randInfection(Disease d);
  void contagion(float prob);
  void spread_contagion(float prob, int sirModel=6);
  void contagionNeighbors(int i, int j);
  tuple<int,float> simulate();
  float herdImmunity();
};
  
