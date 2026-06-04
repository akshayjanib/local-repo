# 29. Description: Convert a tuple of nested tuples
# into a single flat tuple.

# Input:
# t = ((1, 2), (3, 4), (5, 6))

# Output:
# (1, 2, 3, 4, 5, 6)

t = ((1, 2), (3, 4), (5, 6))

result = ()

for item in t:
    result += item

print(result)

