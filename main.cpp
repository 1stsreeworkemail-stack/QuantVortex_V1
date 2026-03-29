#include <iostream>
#include <cmath>
#include <iomanip>

// Standard Normal Cumulative Distribution Function
double normalCDF(double x) {
    return 0.5 * erfc(-x * M_SQRT1_2);
}

// Black-Scholes Call Price Formula
double call_price(double S, double K, double r, double T, double sigma) {
    double d1 = (log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrt(T));
    double d2 = d1 - sigma * sqrt(T);
    return S * normalCDF(d1) - K * exp(-r * T) * normalCDF(d2);
}

int main() {
    double S = 100.0, K = 100.0, r = 0.05, T = 1.0;
    double market_price = 10.45; 
    
    double sigma = 0.5; // Initial Guess
    double tolerance = 1e-6;
    double diff = 1.0; 
    int iterations = 0;

    std::cout << "--- QuantVortex Solver Initialized ---" << std::endl;

    while (std::abs(diff) > tolerance && iterations < 100) {
        double price = call_price(S, K, r, T, sigma);
        
        // Calculate Vega (The Derivative)
        double d1 = (log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrt(T));
        double vega = S * sqrt(T) * (exp(-0.5 * d1 * d1) / sqrt(2 * M_PI));

        diff = price - market_price;
        sigma = sigma - (diff / vega); // Newton-Raphson "Nudge"
        iterations++;
    }

    std::cout << "Converged in " << iterations << " iterations." << std::endl;
    std::cout << "Implied Volatility: " << std::fixed << std::setprecision(4) << sigma * 100 << "%" << std::endl;

    return 0;
}