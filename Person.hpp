#pragma once
#include "Disease.hpp"

class Person{
private:
  bool infected, susceptible, recovered, vaccinated;
  int days, person_sickDays;
  Disease* sickness; //use composition so that multiple people can have the same disease at the samne time (like the flu); sickness doesn't amount to anything much
public:
  Person();
  void get_infected(Disease virus); 
  bool is_infected();
  bool is_vaccinated();
  void get_vaccinated();
  void get_recovered();
  bool is_recovered();
  void one_more_day();
  int get_personDays();
  void one_more_sickDay();
  int get_personSickDays();
  void contact(Disease virus);
  void contact(Person p);
}; 
