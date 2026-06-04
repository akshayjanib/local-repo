# 31. Description: Compute the element-wise sum
# of multiple tuples of equal length.

# Input:
# t1 = (1, 2, 3, 4)
# t2 = (3, 5, 2, 1)
# t3 = (2, 2, 3, 1)

# Output:
# (6, 9, 8, 6)

t1 = (1, 2, 3, 4)
t2 = (3, 5, 2, 1)
t3 = (2, 2, 3, 1)

result = tuple(t1[i] + t2[i] + t3[i] for i in range(len(t1)))

print(result)
