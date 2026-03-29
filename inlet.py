import yfinance as yf
import subprocess
import os
import sys

def run_vortex_with_live_data(ticker_symbol):
    print(f"\n[SCANNING] Fetching Live Market Data for {ticker_symbol}...")
    
    try:
        ticker = yf.Ticker(ticker_symbol)
        
        # 1. Get Current Stock Price (S)
        history = ticker.history(period="1d")
        if history.empty:
            print("Error: Could not fetch stock price. Check your internet.")
            return
        current_price = history['Close'].iloc[-1]
        
        # 2. Get the nearest Option Expiry
        if not ticker.options:
            print(f"Error: No options found for {ticker_symbol}")
            return
            
        target_date = ticker.options[0]
        opts = ticker.option_chain(target_date).calls
        
        # 3. Find the Strike (K) closest to the current Price (S)
        atm_option = opts.iloc[(opts['strike'] - current_price).abs().argsort()[:1]]
        strike = atm_option['strike'].values[0]
        market_price = atm_option['lastPrice'].values[0]

        print(f"[DATA] S: {current_price:.2f} | K: {strike:.2f} | Market Price: {market_price:.2f}")
        
        # THE BRIDGE: Handing data to the C++ Engine
        # We pass S, K, and Market Price as command-line arguments
        vortex_path = "./vortex"
        if os.path.exists(vortex_path):
            print(f"[IGNITION] Launching C++ Vortex Engine...\n")
            subprocess.run([vortex_path, str(current_price), str(strike), str(market_price)])
        else:
            print(f"Error: '{vortex_path}' not found. Did you run 'g++ main.cpp -o vortex'?")

    except Exception as e:
        print(f"An error occurred: {e}")

if __name__ == "__main__":
    # You can change "NVDA" to "TSLA" or "AAPL" to test other stocks
    run_vortex_with_live_data("NVDA")