# 1. Print all 3-digit numbers such that the sum of the cubes of their digits equals the number itself.

for num in range(100, 1000):

    temp = num
    total = 0

    while temp > 0:
        digit = temp % 10
        total += digit * digit * digit
        temp //= 10

    if total == num:
        print(num)