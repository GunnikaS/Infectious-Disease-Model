#include "Random.hpp"
#include "Disease.hpp"
#include "Person.hpp"
#include "Population.hpp"
#include <iostream>
#include <random>
#include <vector>
#include <cmath>
#include <tuple>
using std::cout, std::vector, std::round, std::sqrt, std::ceil, std::floor, std::tuple; 


//the constructors will call this method to initialize the 2D array to having a Person object as each of its elements
void Population::initializeGrid(int rows, int cols){
  for (int i = 0; i < rows; i++){
    vector<Person> row(cols);
    grid.push_back(row);
  }
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      susceptibleList.push_back({i,j}); //we will also initialize the susceptibleList to every person in the population
    }
  }
}
  
//if only one argument is given, assume a square 2D array
Population::Population(int size) : rows(size), cols(size){
  initializeGrid(rows, cols);
}
Population::Population(int rows, int cols) : rows(rows), cols(cols){
  initializeGrid(rows, cols);
}
  
Person& Population::operator()(int i, int j){//we need to return a reference to a Person object so that the actual Person object can be modified (instead of a copy of the object)
  return grid.at(i).at(j);
} //the operator overload needs to be called on a Population object; "this" is a pointer to a Population object, so we can dereference it to call the operator on it

void Population::removeSusceptible(int i, int j){
  for (int susRow = 0; susRow < susceptibleList.size(); susRow++){
    if (susceptibleList.at(susRow).at(0) == i and susceptibleList.at(susRow).at(1) == j){//we have to loop through the 2D array's rows to find the row that matches the integer indices they are holding
      susceptibleList[susRow] = susceptibleList.back();
      susceptibleList.pop_back();
    }
  }
}

//vaccinates a certain percentage of the population
void Population::vaccinate(float vaccination_rate){
  float rate = vaccination_rate/100.f; //to turn the percentage into a decimal
  int vaccinatedCount = 0;
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if (vaccinatedCount >= (rate*rows*cols)){ //this satisfies the condition of probability p affecting pN people
	return;
      }
      if ((*this)(i,j).is_vaccinated() == false){ //the person must not have been vaccinated already (redundant)
	float prob = random_number(1.f);
	if (prob <= rate){
	  (*this)(i,j).get_vaccinated();
	  vaccinatedCount += 1;
	  removeSusceptible(i,j); //vaccinated people cannot be infected
	}
      }
    }
  }
}

void Population::random_infection(Disease d){
  sickness = new Disease(d); 
  float prob = d.getTransmission();
  int infectedCount = 0;
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if (infectedCount >= (prob*rows*cols)){ //this satisfies the condition of probability p infecting pN people
	return;
      }
      if ((*this)(i,j).is_infected() == false and (*this)(i,j).is_vaccinated() == false and (*this)(i,j).is_recovered() == false){
	float rand = random_number(1.f);
	if (rand <= prob){
	  (*this)(i,j).get_infected(d);
	  infectedCount += 1;
	  removeSusceptible(i,j); 
	}
      }
    }
  }
}

//this returns how long a sickness lasts for before an infected person can recover
int Population::duration(){
  return sickness->duration();
}
  
void Population::display(){
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if((*this)(i,j).is_infected()){
	cout<< "+"; //infected
      }
      else if((*this)(i,j).is_recovered() or (*this)(i,j).is_vaccinated()){
	cout<< "-"; //recovered
      }
      else{
	cout << "?"; //susceptible
      }
    }
    cout << "\n";
  }
  cout <<"\n"; 
}

//progression of days for the Population object and each Person object
void Population::one_more_day(){
  dayCount += 1; //days increasing for the population
  //cout << "Day " << dayCount << ":\n"; 
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      (*this)(i,j).one_more_day(); //this is the one_more_day method for each Person object in the Population object
      if ((*this)(i,j).is_infected()){
	(*this)(i,j).one_more_sickDay(); //we have to increase the number of days the infected person has been sick (so that we can calculate when they must recover by
      }
    }
  }
  duration_over(); //this checks to see if the person has been infected long enough to recover from the sickness
  //display(); 
}

//we overload one_more_day so that we can call it from inside the contagion method
void Population::one_more_day(float prob){
  if (((*this).vaccinatedPopulation() + (*this).recoveredPopulation()) == (rows*cols)){
    return;
  }
  spread_contagion(prob);
  one_more_day();
}

//if more days have passed than the duration of the sickness, the sickness is over and all of the people in the Population object recover
void Population::duration_over(){
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).get_personSickDays() >= sickness->duration()){
	(*this)(i,j).get_recovered();
      }
    }
  }
}

int Population::numRows(){
  return rows;
}

int Population::numCols(){
  return cols;
}

int Population::numSickDays(){
  return sickness->duration();
}

int Population::popDays(){
  return dayCount;
} 
//gives the number of healthy (uninfected) people in the population
int Population::healthyPopulation(){
  int healthyCount = 0; 
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).is_infected() == false){
	healthyCount+=1;
      }
    }
  }
  return healthyCount;
}

//gives the number of infected people in the population
int Population::infectedPopulation(){
  int infectedCount = 0;
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if((*this)(i,j).is_infected()){
	infectedCount+=1;
      }
    }
  }
  return infectedCount;
}

int Population::recoveredPopulation(){
  int recoveredCount = 0;
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).is_recovered()){
	recoveredCount += 1;
      }
    }
  }
  return recoveredCount;
}
  
//gives the number of vaccinated (immune) people in the population
int Population::vaccinatedPopulation(){
  int vaccinatedCount = 0;
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).is_vaccinated()){
	vaccinatedCount += 1;
      }
    }
  }
  return vaccinatedCount;
}

int Population::susceptiblePopulation(){
  int susceptibleCount = 0;
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).is_infected() == false and (*this)(i,j).is_recovered()== false and (*this)(i,j).is_vaccinated() == false){
	susceptibleCount += 1;
      }
    }
  }
  return susceptibleCount;
}

//first we need to infect a random person in the population
void Population::randInfection(Disease d){
  sickness = new Disease(d);
  int randRow = 0;
  int randCol = 0;
  while (true){
    randRow = floor(random_number(rows)); //we need to use floor to make sure that we don't index out of bounds
    randCol = floor(random_number(cols));
    if ((*this)(randRow, randCol).is_vaccinated() == false){
      break; //we need to keep generating random array indices until we get a Person object that is not vaccinated (so they can actually be infected)
    }
  }
  (*this)(randRow, randCol).get_infected(*sickness);
  removeSusceptible(randRow, randCol); 
  one_more_day(); //run the first day of the simulation
}

void Population::contagion(float prob){
  //first, we need to identify all of the people who are infected and on the edge of the grid (for the wave-like simulation)
  bool edgeInfected = false;
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).is_infected()){
	if (i == 0 or i == (rows-1) or j == 0 or j == (cols-1)){
	  edgeInfected = true;
	}
      }
    }
  }
#if 0
  if (edgeInfected == true){
    for (int i = 0; i < ((1.f/prob) * ceil(sqrt(rows*cols))); i++){
      one_more_day(prob); //we need to progress by square root of N days
    }
    return;
  }
#endif

  one_more_day(prob);
}

void Population::spread_contagion(float prob, int sirModel){ //sirModel is how many people each infected person has to come in contact with 
  if (susceptibleList.size()==0){
    return;
  }
  vector<vector<int>> infectedArray;
  //this gives us a list of all of the infected people at the start of the day (before they spread it to others); if we didn't extract this list, even the people who got infected today would infect others right now as well
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).is_infected()){
	vector<int> v = {i,j}; //each infected person's indices are stored in an individual row in the array
	infectedArray.push_back(v);
      }
    }
  }
  for (vector<int> r : infectedArray){
    contactCount = 0;
    while (contactCount < sirModel){
      if (susceptibleList.size()==0){ //this means the disease has run its course
	return;
      }
      int randSus = floor(random_number(susceptibleList.size())); //floor method to remain in bounds
      int irand = susceptibleList.at(randSus).at(0);
      int jrand = susceptibleList.at(randSus).at(1);
      if (irand == r.at(0) and jrand == r.at(1)){ //yyou cannot infect yourself
	continue;
      }
      contactCount += 1; //contact has been made, regardless of if the second person was infected or not
      if (random_number(1.f) <= prob){
	(*this)(irand, jrand).get_infected(*sickness);
	removeSusceptible(irand, jrand); 
      }
    }
  }
}

//this method was for one of the exercises where the infected person had to infect exactly two of its neighbors
void Population::contagionNeighbors(int i, int j){
  vector<vector<int>> neighbors; //first see which neighbors you even have (in case you have windows, etc)
  if (j > 0){
    neighbors.push_back({i, j-1});
  }
  if (j < (cols-1)){
    neighbors.push_back({i, j+1});
  }
  if (i > 0){
    neighbors.push_back({i-1, j});
  }
  if (i < (rows-1)){
    neighbors.push_back({i+1, j});
  }
  //neighbors is a 2D array that contains the indices of the available neighbors of the infected Person
  for (int i = 0; i < 2; i++){
    float randNeighbor = floor(random_number(neighbors.size()));
    float rand = random_number(1.f);
    if (rand <= sickness->getTransmission()){
      (*this)(neighbors.at(randNeighbor).at(0), neighbors.at(randNeighbor).at(1)).get_infected(*sickness);
    }
    neighbors.erase(neighbors.begin() + randNeighbor); //inefficient method to remove elements from the vector
  }
  int contactCount = 2; //2 neighbors
}

tuple<int,float> Population::simulate(){
  while ((*this).infectedPopulation() != 0){ //this will stop the simulation if the disease dies out
    contagion(sickness->getTransmission());
  }
  float immunity = herdImmunity();
  return {dayCount, immunity};
}

float Population::herdImmunity(){
  int totalUnvaccinated = 0; //denominator
  int notInfected = 0; //numerator
  for (int i = 0; i < rows; i++){
    for (int j = 0; j < cols; j++){
      if ((*this)(i,j).is_vaccinated() == false){
	totalUnvaccinated+=1;
	if ((*this)(i,j).is_recovered() == false and (*this)(i,j).is_infected() == false){
	  notInfected++;
	}
      }
    }
  }
  float herdImmunityFrac = float(notInfected)/(totalUnvaccinated);
  cout << herdImmunityFrac << "\n";
  return herdImmunityFrac; 
}

  
