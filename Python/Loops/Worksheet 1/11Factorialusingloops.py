# 11.Take a number as input and calculate its factorial using loops (no recursion).

n = int(input("Enter the Number: "))
sum = 1

for i in range(1, n + 1):
    sum = sum * i

print("factorial: ",sum)