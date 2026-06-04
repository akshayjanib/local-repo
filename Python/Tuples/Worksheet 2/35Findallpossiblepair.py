# 35. Description: Find all possible pair combinations
# from two tuples.

# Input:
# t1 = (1, 2)
# t2 = (3, 4)

# Output:
# [(1, 3), (1, 4), (2, 3), (2, 4)]

t1 = (1, 2)
t2 = (3, 4)

result = []

for a in t1:

    for b in t2:
        result.append((a, b))

print(result)

