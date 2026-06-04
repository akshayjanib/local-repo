# 27. Description: For each tuple in a list,
# calculate the sum of its elements.

# Input:
# lst = [(1, 2), (2, 3), (3, 4)]

# Output:
# [3, 5, 7]

lst = [(1, 2), (2, 3), (3, 4)]

result = [sum(t) for t in lst]

print(result)

