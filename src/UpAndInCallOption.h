#ifndef UPANDINCALLOPTION_H
#define UPANDINCALLOPTION_H

#include <vector>

class UpAndInCallOption {
public:
  UpAndInCallOption(int nInt_,
                    double strike_,
                    double spot_,
                    double vol_,
                    double r_,
                    double expiry_,
                    double barrier_);
  
  ~UpAndInCallOption(){}
  
  void generatePath();
  double getUpAndInCallPrice(unsigned long int nReps);
  
  // AsianOption-style: public members
  std::vector<double> thisPath;
  bool hitBarrier;
  
  int nInt;
  double strike;
  double spot;
  double vol;
  double r;
  double expiry;
  double barrier;
};

#endif
