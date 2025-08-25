#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
TradingView Alert Webhook Tester
Sends mock alerts to Make.com webhook for ESP32 testing

Usage:
  python test_webhook.py --url YOUR_WEBHOOK_URL [options]

Options:
  --url URL         Make.com webhook URL (required)
  --count N         Number of alerts to send (default: 1)
  --delay N         Delay between alerts in seconds (default: 2)
  --interactive     Interactive mode for manual alert creation
  --burst           Send all alerts at once
  --ticker SYMBOL   Specific ticker symbol (default: random)
  --action ACTION   Specific action BUY/SELL (default: random)
"""

import requests
import json
import time
import random
import argparse
import uuid
from datetime import datetime, timezone

# Sample tickers and trading actions
SAMPLE_TICKERS = [
    "BTCUSD", "ETHUSD", "ADAUSD", "SOLUSD", "DOTUSD",
    "AAPL", "GOOGL", "TSLA", "MSFT", "AMZN",
    "EURUSD", "GBPUSD", "USDJPY", "AUDUSD", "USDCAD",
    "SPY", "QQQ", "IWM", "GLD", "SLV"
]

ACTIONS = ["BUY", "SELL", "LONG", "SHORT"]

SAMPLE_MESSAGES = [
    "Price broke above resistance",
    "RSI oversold signal",
    "Moving average crossover",
    "Volume spike detected",
    "Support level bounce",
    "Breakout confirmed",
    "Trend reversal signal",
    "Fibonacci retracement",
    "Bollinger band squeeze",
    "MACD bullish crossover",
    "Price action signal",
    "Technical analysis alert"
]

def generate_random_alert():
    """Generate a random trading alert"""
    ticker = random.choice(SAMPLE_TICKERS)
    action = random.choice(ACTIONS)
    
    # Generate realistic prices based on asset type
    if ticker.endswith("USD") and len(ticker) == 6:  # Crypto
        if ticker.startswith("BTC"):
            price = round(random.uniform(30000, 70000), 2)
        elif ticker.startswith("ETH"):
            price = round(random.uniform(1500, 4000), 2)
        else:
            price = round(random.uniform(0.10, 100), 4)
    elif ticker in ["SPY", "QQQ", "IWM"]:  # ETFs
        price = round(random.uniform(200, 500), 2)
    elif ticker in ["GLD", "SLV"]:  # Commodities
        price = round(random.uniform(150, 200), 2)
    elif len(ticker) == 6 and ticker[3:] == "USD":  # Forex
        price = round(random.uniform(0.8, 1.8), 5)
    else:  # Stocks
        price = round(random.uniform(50, 300), 2)
    
    return {
        "id": str(uuid.uuid4()),
        "ticker": ticker,
        "price": price,
        "action": action,
        "message": random.choice(SAMPLE_MESSAGES),
        "timestamp": datetime.now(timezone.utc).isoformat()
    }

def create_custom_alert():
    """Interactive alert creation"""
    print("\n--- Create Custom Alert ---")
    
    ticker = input("Ticker symbol (e.g., BTCUSD): ").upper().strip()
    if not ticker:
        ticker = "BTCUSD"
    
    try:
        price = float(input("Price (e.g., 45000.50): "))
    except ValueError:
        price = 45000.50
    
    action = input("Action (BUY/SELL/LONG/SHORT): ").upper().strip()
    if action not in ACTIONS:
        action = "BUY"
    
    message = input("Message: ").strip()
    if not message:
        message = "Custom alert"
    
    return {
        "id": str(uuid.uuid4()),
        "ticker": ticker,
        "price": price,
        "action": action,
        "message": message,
        "timestamp": datetime.now(timezone.utc).isoformat()
    }

def send_alert(webhook_url, alert):
    """Send alert to Make.com webhook"""
    try:
        # Wrap alert in the expected format
        payload = {
            "alerts": [alert],
            "count": 1
        }
        
        headers = {
            "Content-Type": "application/json",
            "User-Agent": "TradingView-Webhook-Tester/1.0"
        }
        
        print(f"Sending alert: {alert['ticker']} {alert['action']} ${alert['price']}")
        print(f"Message: {alert['message']}")
        
        response = requests.post(
            webhook_url, 
            json=payload, 
            headers=headers, 
            timeout=10
        )
        
        if response.status_code == 200:
            print(f"SUCCESS: Alert sent successfully (HTTP {response.status_code})")
            if response.text:
                print(f"Response: {response.text[:200]}")
        else:
            print(f"ERROR: HTTP {response.status_code}")
            print(f"Response: {response.text[:200]}")
            
        return response.status_code == 200
        
    except requests.exceptions.Timeout:
        print("ERROR: Request timeout")
        return False
    except requests.exceptions.ConnectionError:
        print("ERROR: Connection failed")
        return False
    except Exception as e:
        print(f"ERROR: {e}")
        return False

def main():
    parser = argparse.ArgumentParser(
        description="TradingView Alert Webhook Tester",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  python test_webhook.py --url https://hook.eu1.make.com/your-webhook-id
  python test_webhook.py --url https://hook.eu1.make.com/your-webhook-id --count 5
  python test_webhook.py --url https://hook.eu1.make.com/your-webhook-id --interactive
  python test_webhook.py --url https://hook.eu1.make.com/your-webhook-id --ticker BTCUSD --action BUY
        """
    )
    
    parser.add_argument("--url", required=True, help="Make.com webhook URL")
    parser.add_argument("--count", type=int, default=1, help="Number of alerts to send")
    parser.add_argument("--delay", type=float, default=2.0, help="Delay between alerts (seconds)")
    parser.add_argument("--interactive", action="store_true", help="Interactive mode")
    parser.add_argument("--burst", action="store_true", help="Send all alerts at once")
    parser.add_argument("--ticker", help="Specific ticker symbol")
    parser.add_argument("--action", choices=ACTIONS, help="Specific action")
    
    args = parser.parse_args()
    
    print("TradingView Alert Webhook Tester")
    print(f"Target URL: {args.url}")
    print("-" * 50)
    
    alerts_sent = 0
    successful_sends = 0
    
    try:
        if args.interactive:
            # Interactive mode
            while True:
                alert = create_custom_alert()
                
                if send_alert(args.url, alert):
                    successful_sends += 1
                alerts_sent += 1
                
                cont = input("\nSend another alert? (y/N): ").lower().strip()
                if cont not in ['y', 'yes']:
                    break
                    
        else:
            # Automatic mode
            alerts = []
            
            for i in range(args.count):
                if args.ticker or args.action:
                    # Use specified parameters
                    alert = generate_random_alert()
                    if args.ticker:
                        alert["ticker"] = args.ticker.upper()
                    if args.action:
                        alert["action"] = args.action.upper()
                else:
                    # Fully random
                    alert = generate_random_alert()
                
                alerts.append(alert)
            
            if args.burst:
                # Send all alerts at once
                payload = {
                    "alerts": alerts,
                    "count": len(alerts)
                }
                
                print(f"Sending {len(alerts)} alerts in burst mode...")
                
                try:
                    response = requests.post(
                        args.url,
                        json=payload,
                        headers={"Content-Type": "application/json"},
                        timeout=30
                    )
                    
                    if response.status_code == 200:
                        print(f"SUCCESS: All {len(alerts)} alerts sent successfully")
                        successful_sends = len(alerts)
                    else:
                        print(f"ERROR: Burst send failed: HTTP {response.status_code}")
                    
                    alerts_sent = len(alerts)
                    
                except Exception as e:
                    print(f"ERROR: Burst send error: {e}")
                    alerts_sent = len(alerts)
                    
            else:
                # Send alerts individually with delay
                for i, alert in enumerate(alerts):
                    print(f"\n[{i+1}/{len(alerts)}]", end=" ")
                    
                    if send_alert(args.url, alert):
                        successful_sends += 1
                    alerts_sent += 1
                    
                    # Delay between alerts (except for the last one)
                    if i < len(alerts) - 1:
                        print(f"Waiting {args.delay} seconds...")
                        time.sleep(args.delay)
    
    except KeyboardInterrupt:
        print("\n\nInterrupted by user")
    
    # Summary
    print("\n" + "=" * 50)
    print("Summary")
    print(f"Alerts sent: {alerts_sent}")
    print(f"Successful: {successful_sends}")
    print(f"Failed: {alerts_sent - successful_sends}")
    
    if alerts_sent > 0:
        success_rate = (successful_sends / alerts_sent) * 100
        print(f"Success rate: {success_rate:.1f}%")

if __name__ == "__main__":
    main()