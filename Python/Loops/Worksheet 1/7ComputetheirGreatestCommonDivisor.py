# 7. Ask for two numbers and compute their Greatest Common Divisor (GCD) using loops.

a = 48
b = 18

while b != 0:
    a, b = b, a % b

print("GCD =", a)