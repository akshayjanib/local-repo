# 12.Question: Write a function factorial(n) that uses recursion to calculate the factorial of a number.
# Sample data:
# print(factorial(5))
# Expected output:
# 120

def factorial(num):
    if num == 0:
        return 1
    else:
        return num * factorial(num-1)

num = int(input("Enter the Number: "))

print(factorial(num))