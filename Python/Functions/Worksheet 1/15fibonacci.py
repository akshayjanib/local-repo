# 15. Question: Write a recursive function fibonacci(n)
# that returns the nth Fibonacci number.

# Sample data:
# print(fibonacci(6))

# Expected output:
# 8

def fibonacci(n):

    if n == 0:
        return 0

    elif n == 1:
        return 1

    return fibonacci(n - 1) + fibonacci(n - 2)

print(fibonacci(6))