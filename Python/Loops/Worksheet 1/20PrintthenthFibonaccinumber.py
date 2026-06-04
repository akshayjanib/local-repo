# 20. Input n and print the nth Fibonacci number using only variable updates and a loop.

n = 10

a = 0
b = 1

for i in range(n):
    a, b = b, a + b

print(a)