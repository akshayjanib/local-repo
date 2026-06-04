# 21. Description: Sort a list of (name, age) tuples
# by the second element (age) in ascending order.

# Input:
# lst = [("Alice", 25), ("Bob", 20), ("Eve", 22)]

# Output:
# [("Bob", 20), ("Eve", 22), ("Alice", 25)]

lst = [("Alice", 25), ("Bob", 20), ("Eve", 22)]

result = sorted(lst, key=lambda x: x[1])

print(result)

