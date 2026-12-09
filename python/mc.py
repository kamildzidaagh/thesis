import json
import sys
from datetime import datetime, timezone

import numpy as np

paths = 100000
year = 365*24*3600


def mc_price(s0, k, sigma, t, n, seed):
    rng = np.random.default_rng(seed)
    z = rng.standard_normal(n)
    s_t = s0*np.exp(-0.5*sigma**2*t + sigma*np.sqrt(t)*z)
    payoff = np.maximum(s_t - k, 0)
    return payoff.mean(), payoff.std(ddof=1)/np.sqrt(n)


def parse(option):
    parts = option.split('-')
    if len(parts) != 4 or parts[0] != 'BTC' or parts[3] != 'C':
        sys.exit(f'not a BTC call option: {option}')
    strike = float(parts[2])
    expiry = datetime.strptime(parts[1], '%d%b%y').replace(hour=8, tzinfo=timezone.utc)
    return strike, expiry


def main():
    sigma = None
    ticker = None
    seed = 0

    for line in sys.stdin:
        message = json.loads(line)
        if 'error' in message:
            sys.exit(f"{message['error']}")
        if message.get('id') == 1:
            if not any(channel.startswith('ticker.') for channel in message['result']):
                sys.exit('wrong name')
            continue
        if message.get('method') != 'subscription':
            continue
        channel = message['params']['channel']
        data = message['params']['data']

        if channel.startswith('deribit_volatility_index'):
            sigma = data['volatility']/100
        elif channel.startswith('ticker'):
            if ticker is None:
                option = channel.split('.')[1]
                strike, expiry = parse(option)
                print(f'{option}: call, strike {strike:,.0f} USD, expiry {expiry:%Y-%m-%d %H:%M} UTC', flush=True)
            ticker = data
        elif sigma and ticker:
            btc_index = data['price']
            forward = ticker['underlying_price']
            t = (expiry.timestamp() - data['timestamp']/1000)/year
            if t <= 0:
                sys.exit(f'{option} has expired')
            seed += 1
            price, se = mc_price(forward, strike, sigma, t, paths, seed)

            to_usd = btc_index/forward
            mc_usd = price*to_usd
            half_width = 1.96*se*to_usd
            bid_usd = (ticker['best_bid_price'] or 0)*btc_index
            ask_usd = (ticker['best_ask_price'] or 0)*btc_index
            print(f'BTC {btc_index:,.0f}   ours {mc_usd:,.0f} +/- {half_width:,.0f}   Deribit bid {bid_usd:,.0f} ask {ask_usd:,.0f} USD', flush=True)


if __name__ == '__main__':
    try:
        main()
    except KeyboardInterrupt:
        pass
