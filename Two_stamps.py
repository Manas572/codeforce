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
    n,m=map(int,input().split())
    s=[tuple(map(int,input().split())) for _ in range(n)]
    t=[tuple(map(int,input().split())) for _ in range(m)]
    s.sort()
    t.sort()
    k1=(t[0][0]-s[0][0],t[0][1]-s[0][1])
    k2=(t[m-1][0]-s[n-1][0],t[m-1][1]-s[n-1][1])
    u=[]
    for i in range(n):
        u.append((s[i][0]+k1[0],s[i][1]+k1[1]))
        u.append((s[i][0]+k2[0],s[i][1]+k2[1]))
    u.sort()
    u1=sorted(set(u))
    if len(u1)!=m:
        print(-1)
        return
    for i in range(m):
        if t[i]!=u1[i]:
            print(-1)
            return
    print(2)
    print(*k1)
    print(*k2)


def main():
    t = 1
    for _ in range(t):
        solve()

if __name__ == '__main__':
    main()