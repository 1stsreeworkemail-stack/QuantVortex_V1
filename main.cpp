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

int main(int argc, char* argv[]) {
    // 1. Safety Check: Did Python send us the 3 required numbers?
    // argc is the count of arguments. 1 is the program name, 2-4 are S, K, and Price.
    if (argc < 4) {
        std::cout << "Usage: ./vortex <StockPrice> <StrikePrice> <MarketPrice>" << std::endl;
        return 1;
    }

    // 2. Convert the "shouted" strings from Python into numbers (doubles)
    double S = std::stod(argv[1]);
    double K = std::stod(argv[2]);
    double market_price = std::stod(argv[3]);
    
    // Fixed variables for now
    double r = 0.05; // 5% interest rate
    double T = 0.1;  // ~1 month to expiry
    
    double sigma = 0.5; // Initial Guess
    double tolerance = 1e-6;
    double diff = 1.0; 
    int iterations = 0;

    std::cout << "[VORTEX] Processing Live Data..." << std::endl;

    // 3. The Math Loop
    while (std::abs(diff) > tolerance && iterations < 100) {
        double price = call_price(S, K, r, T, sigma);
        
        // Calculate Vega (The Derivative)
        double d1 = (log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrt(T));
        double vega = S * sqrt(T) * (exp(-0.5 * d1 * d1) / sqrt(2 * M_PI));

        diff = price - market_price;
        sigma = sigma - (diff / vega); // Newton-Raphson "Nudge"
        iterations++;
    }

    std::cout << ">>> Calculation Complete <<<" << std::endl;
    std::cout << "Live Implied Volatility: " << std::fixed << std::setprecision(2) << sigma * 100 << "%" << std::endl;

    return 0;
}