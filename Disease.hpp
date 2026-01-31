#pragma once

class Disease{
private:
  float transmissionChance;
  int sickDays;
public:
  Disease();
  Disease(int days);
  Disease(float prob);
  Disease(float prob, int days);

  float getTransmission();
  int duration();
  float transfer_probability();
}; 
