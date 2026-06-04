# 25. Description: Count the number of tuples where every element
# is divisible by a given integer K.

# Input:
# lst = [(3, 6), (9, 12, 15), (4, 8)]
# K = 3

# Output:
# 2

lst = [(3, 6), (9, 12, 15), (4, 8)]

K = 3

count = 0

for t in lst:

    if all(num % K == 0 for num in t):
        count += 1

print(count)

