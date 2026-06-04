# 2. For a given number, print its multiplication table from 1 to 10, but don’t use the * operator.

n = 5

for i in range(1, 11):

    result = 0

    for j in range(i):
        result += n

    print(n, "x", i, "=", result)