#include <cmath>
#include "UpAndInCallOption.h"
#include "getOneGaussianByBoxMueller.h"

UpAndInCallOption::UpAndInCallOption(
  int nInt_,
  double strike_,
  double spot_,
  double vol_,
  double r_,
  double expiry_,
  double barrier_)
{
  nInt   = nInt_;
  strike = strike_;
  spot   = spot_;
  vol    = vol_;
  r      = r_;
  expiry = expiry_;
  barrier = barrier_;
  
  generatePath();
}

void UpAndInCallOption::generatePath()
{
  const double dt = expiry / static_cast<double>(nInt);
  const double drift = (r - 0.5 * vol * vol) * dt;
  const double volStep = vol * std::sqrt(dt);
  
  thisPath.clear();
  thisPath.reserve(nInt);
  
  // Barrier active from pricing time (t=0)
  hitBarrier = (spot >= barrier);
  
  double logS = std::log(spot);
  
  for (int i = 0; i < nInt; ++i)
  {
    const double Z = getOneGaussianByBoxMueller();
    logS += drift + volStep * Z;
    
    const double St = std::exp(logS);
    thisPath.push_back(St);
    
    // Discrete monitoring between pricing and expiry
    if (St >= barrier) hitBarrier = true;
  }
}

double UpAndInCallOption::getUpAndInCallPrice(unsigned long int nReps)
{
  double runningSum = 0.0;
  
  for (unsigned long int i = 0; i < nReps; ++i)
  {
    generatePath();
    const double ST = thisPath.back();
    
    if (hitBarrier)
    {
      const double payoff = ST - strike;
      if (payoff > 0.0) runningSum += payoff;
    }
  }
  
  const double mean = runningSum / static_cast<double>(nReps);
  return std::exp(-r * expiry) * mean;
}

