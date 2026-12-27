#include <iostream>
#include <random>
#include <algorithm>
#include <cmath>

double normal_cdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

int main() {
    std::cout << "Monte Carlo\n";
    int trials = 1000000;
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> uniform(0.0, 1.0);
    int inside = 0;
    for (int i = 0; i < trials; i++) {
        double x = uniform(rng);
        double y = uniform(rng);
        if (x * x + y * y <= 1.0) {
            inside++;
        }
    }
    std::cout << "Inside: " << inside << "\n";
    double pi = 4.0 * inside / trials;
    std::cout << "Pi Estimate: " << pi << "\n";
    double strike = 105.0;
    double spot = 100.0;
    double rate = 0.05;
    double vol = 0.2;
    double years = 1.0;
    std::normal_distribution<double> normal(0.0, 1.0);
    double total = 0.0;
    double total_sq = 0.0;
    for (int i = 0; i < trials; i++) {
        double z = normal(rng);
        double stock = spot * std::exp((rate - 0.5 * vol * vol) * years + vol * std::sqrt(years) * z);
        double payoff = std::max(stock - strike, 0.0);
        total += payoff;
        total_sq += payoff * payoff;
    }
    double price = std::exp(-rate * years) * total / trials;
    std::cout << "Option Price: " << price << "\n";
    double mean = total / trials;
    double variance = total_sq / trials - mean * mean;
    double std_error = std::exp(-rate * years) * std::sqrt(variance / trials);
    double d1 = (std::log(spot / strike) + (rate + 0.5 * vol * vol) * years) / (vol * std::sqrt(years));
    double d2 = d1 - vol * std::sqrt(years);
    double black_scholes_price = spot * normal_cdf(d1) - strike * std::exp(-rate * years) * normal_cdf(d2);
    std::cout << "Black-Scholes Price: " << black_scholes_price << "\n";
    std::cout << "Standard Error: " << std_error << "\n";

    return 0;
}
