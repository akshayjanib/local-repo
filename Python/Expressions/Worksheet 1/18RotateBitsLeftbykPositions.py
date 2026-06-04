# 18. Rotate Bits Left by k Positions
# Given a number (assume 8 bits) and a value k, write an expression to rotate its bits to the left by k positions.

n = 150
k = 2

print(((n << k) & 255) | (n >> (8 - k)))