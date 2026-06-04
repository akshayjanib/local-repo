# 13. Description: Remove a specific element from a tuple
# by converting it to a list and back.

# Input:
# t = (1, 2, 3, 4)
# Remove: 2

# Output:
# (1, 3, 4)

t = (1, 2, 3, 4)

temp = list(t)

temp.remove(2)

t = tuple(temp)

print(t)

