#include "Person.hpp"
#include "Disease.hpp"
#include <iostream>
#include <random>
#include<vector>

float random_number(float high); 
Person::Person(){
  infected = false;
  recovered = false;
  vaccinated = false;
}
void Person::get_infected(Disease virus){ //cannot be infected if the person is vaccinated, recovered, or currently infected
  if (recovered == false and vaccinated == false and infected == false){
    infected = true;
    sickness = new Disease(virus);
  }
}

bool Person::is_infected(){ return infected; }
bool Person::is_vaccinated(){ return vaccinated; }
void Person::get_vaccinated(){
  vaccinated = true;
  infected = false;
}
void Person::get_recovered(){
  recovered = true;
  infected = false;
}
bool Person::is_recovered(){ return recovered; }
void Person::one_more_day(){ days++; }
int Person::get_personDays(){ return days; }
void Person::one_more_sickDay(){ person_sickDays++; }
int Person::get_personSickDays(){ return person_sickDays; }
void Person::contact(Disease virus){
  float probability = random_number(1.f);
  if (vaccinated == false and recovered == false){
    if (probability <= virus.getTransmission()){
      get_infected(virus);
    }
  }
}
void Person::contact(Person p){//function overloading; pass in a person so that people can infect each other after contact
  float probability = random_number(1.f);
  if (vaccinated == false and recovered == false){
    if (p.sickness != nullptr){ //the person can only be infected if they are not vaccinated, have not already been infected (recovered now), or currently infected
      Disease* virus = p.sickness; //pointer
      if (probability <= (*virus).getTransmission()){
	get_infected(*virus);
      }
    }
  }
}
  
