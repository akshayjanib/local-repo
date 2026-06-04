# 12. Check if a Number is a Power of Two
# Write a single Boolean expression to check if a number is a power of two.

n = 32

print(n > 0 and (n & (n - 1)) == 0)