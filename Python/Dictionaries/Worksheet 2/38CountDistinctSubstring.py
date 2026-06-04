"""38. Count Distinct Substrings (Rabin-Karp)
Count all distinct substrings of a string using Rabin-Karp algorithm and a dictionary.
Input: s = "abc"
Expected Output: 6"""
s = "abc"

seen = set()
base = 31
mod = 10**9 + 7

n = len(s)

for i in range(n):
    hash_val = 0
    for j in range(i, n):
        hash_val = (hash_val * base + ord(s[j])) % mod
        seen.add(hash_val)

print(len(seen))