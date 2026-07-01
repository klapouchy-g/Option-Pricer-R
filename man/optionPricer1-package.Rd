\name{EuropeanUpandIn}
\docType{package}
\title{
  Computation of the theoretical price of an option based on Monte Carlo simulation.
}
\description{
  Implements Monte Carlo pricing of European-style calls, 
  including an up-and-in barrier call that becomes active once the simulated underlying price reaches a specified barrier before expiry. 
  Uses Rcpp/C++ and simple R functions to control paths and time steps.
}
\details{
 The two core user-facing functions are getUpAndInCallPriceMC() and getCallPrice(). 
 getUpAndInCallPriceMC(
 Expiry, 
 Strike,
 Spot,
 Vol,
 r,
 Barrier,
 nSteps,
 NumberOfPaths) prices a European up-and-in call option under a GBM-style simulation: each simulated price path is discretized into {nSteps} time points over [0,Expiry],
 the option is treated as knocked in if the simulated underlying reaches/exceeds {Barrier} at any step before expiry,
 and the payoff {max(S_T-Strike,0)} is then discounted using {r},
 {NumberOfPaths} controls how many independent simulated paths are used (more paths reduce Monte Carlo noise but increase runtime). 
 The arguments are: {Expiry} (time to maturity in years), {Strike} (strike price), {Spot} (initial underlying price), {Vol} (annualized volatility), {r} (annualized continuously-compounded risk-free rate), {Barrier} (up-and-in barrier level), {nSteps} (number of discretization steps used to monitor the barrier), and {NumberOfPaths} (number of Monte Carlo simulations). 
 For benchmarking/sanity checks, {getCallPrice(Expiry, Strike, Spot, Vol, r, NumberOfPaths)} returns a Monte Carlo estimate of the corresponding vanilla European call price with the same market inputs but without a barrier.
}

\author{
Kacper Geisshirt

Maintainer: Kacper Geisshirt <geisshirtkacper@email.com>
}

\keyword{ package }

