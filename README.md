# Monte Carlo Option Pricer

A small C++ program that prices a European call option by simulation and checks the result against the Black-Scholes formula.

## How it works

1. **Warm-up:** estimates pi by throwing random points at a square and counting how many land inside a quarter circle.
2. **Simulate:** generates 1,000,000 random stock prices one year ahead, using geometric Brownian motion.
3. **Payoff:** for each price, works out what the option pays: `max(stock - strike, 0)`.
4. **Price:** averages the payoffs and discounts the average to today's value.
5. **Check:** compares the result with the exact Black-Scholes price and reports the standard error.

## Results

| | Value |
|---|---|
| Monte Carlo price | 8.00905 |
| Black-Scholes price | 8.02135 |
| Standard error | 0.0131714 |

The two prices differ by 0.0123, which is within one standard error.

Inputs: spot 100, strike 105, rate 5%, volatility 20%, 1 year, 1,000,000 trials, seed 42.

## How to run

```
clang++ main.cpp -o main
./main
```

## Limitations

- Assumes constant volatility and a constant interest rate.
- Prices only a European call, with the inputs set in the code.

## What I learned

- The error shrinks with the square root of the number of trials, so halving it takes four times as many.
- Checking a simulation against a known answer is a good way to test that it works.
- How C++ differs from Python, such as declaring types and integer division.
