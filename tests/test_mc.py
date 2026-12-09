import sys
from math import erf, log, sqrt
from pathlib import Path

sys.path.append(str(Path(__file__).parent.parent / 'python'))
from mc import mc_price


def test_standard_error():
    t = 30/365
    _, se1 = mc_price(1.0, 1.0, 0.6, t, 100000, seed=1)
    _, se4 = mc_price(1.0, 1.0, 0.6, t, 400000, seed=2)
    assert abs(se4/se1 - 0.5) <= 0.03*0.5


def black76_call(f, k, sigma, t):
    d1 = (log(f/k) + 0.5*sigma**2*t)/(sigma*sqrt(t))
    d2 = d1 - sigma*sqrt(t)
    def n(x):
        return 0.5*(1 + erf(x/sqrt(2)))
    return f*n(d1) - k*n(d2)


def test_matches_black76():
    t = 30/365
    for k in (0.8, 1.0, 1.2):
        price, se = mc_price(1.0, k, 0.6, t, 400000, seed=3)
        assert abs(price - black76_call(1.0, k, 0.6, t)) < 4*se
