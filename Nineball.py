import sys
import math
from collections import defaultdict, Counter, deque
from heapq import heappush, heappop, heapify
from bisect import bisect_left, bisect_right
from itertools import accumulate, permutations, combinations

input = sys.stdin.readline

MOD = 10**9 + 7
INF = float('inf')
MAXN = 10**6

# -------- Fast Input --------
def ints():
    return list(map(int, input().split()))

# -------- Binary Exponentiation --------
def modpow(a, e, mod=MOD):
    return pow(a, e, mod)

# -------- Modular Inverse --------
def modinv(a, mod=MOD):
    return pow(a, mod - 2, mod)

# -------- Combinatorics --------
fact = [1]
invfact = [1]

def init_combinatorics(n):
    global fact, invfact
    fact = [1] * (n + 1)
    for i in range(1, n + 1):
        fact[i] = fact[i - 1] * i % MOD

    invfact = [1] * (n + 1)
    invfact[n] = modinv(fact[n])
    for i in range(n, 0, -1):
        invfact[i - 1] = invfact[i] * i % MOD

def nCr(n, r):
    if r < 0 or r > n:
        return 0
    return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD

# -------- Solve --------
def solve():
    n=int(input())
    l=list(map(int,input().split()))
    l.sort()
    if l[n-1]!=9:
        print(-1)
    else:
        print(l[0])

def main():
    #t = int(input())
    for _ in range(1):
        solve()

if __name__ == '__main__':
    main()