# 12. Description: Add an item to a tuple by converting it to a list and back to a tuple.

# Input:
# t = (1, 2, 3)
# Add: 4

# Output:
# (1, 2, 3, 4)

t = (1, 2, 3)

temp = list(t)

temp.append(4)

t = tuple(temp)

print(t)

