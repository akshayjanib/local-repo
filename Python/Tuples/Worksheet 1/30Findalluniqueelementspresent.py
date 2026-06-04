# 30. Description: Find all unique elements present
# in a tuple of tuples using set logic.

# Input:
# t = ((1, 2), (2, 3), (4, 5))

# Output:
# {1, 2, 3, 4, 5}

t = ((1, 2), (2, 3), (4, 5))

result = set()

for item in t:

    result.update(item)

print(result)
