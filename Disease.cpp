#include "Random.hpp"
#include "Disease.hpp"
#include <iostream>
#include <random>
using std::cout;

Disease::Disease() : transmissionChance(random_number(1.f)), sickDays(0) {}
Disease::Disease(int days): transmissionChance(random_number(1.f)), sickDays(days){}
Disease::Disease(float prob): transmissionChance(prob), sickDays(0){}
Disease::Disease(float prob, int days): transmissionChance(prob), sickDays(days){}

float Disease::getTransmission(){ return transmissionChance; }
int Disease::duration(){ return sickDays; } //49.3 bonus requires the function to return a reference to the private variable so that we can set their values without passing values in as arguments each time
float Disease::transfer_probability(){ return transmissionChance; }
