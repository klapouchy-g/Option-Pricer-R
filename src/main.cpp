#include <Rcpp.h>
#include "runSimpleMonteCarlo1.h"
#include "UpAndInCallOption.h"

using namespace Rcpp;

// Vanilla European call (kept)
// [[Rcpp::export]]
double getCallPrice(double Expiry = 0.5,
                    double Strike = 100,
                    double Spot   = 120,
                    double Vol    = 0.2,
                    double r      = 0.06,
                    unsigned long int NumberOfPaths = 10000)
{
  Rcpp::RNGScope scope;
  return runSimpleMonteCarlo1(Expiry, Strike, Spot, Vol, r, NumberOfPaths);
}

// European up-and-in call 
// Barrier active from pricing to expiry
// [[Rcpp::export]]
double getUpAndInCallPriceMC(double Expiry = 0.75,
                             double Strike = 110,
                             double Spot   = 105,
                             double Vol    = 0.21,
                             double r      = 0.05,
                             double Barrier = 125,
                             int nSteps = 252,
                             unsigned long int NumberOfPaths = 100000)
{
  Rcpp::RNGScope scope;
  
  UpAndInCallOption opt(nSteps, Strike, Spot, Vol, r, Expiry, Barrier);
  return opt.getUpAndInCallPrice(NumberOfPaths);
}
