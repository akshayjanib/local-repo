# 15. Description: Convert a tuple of string numbers
# to a tuple of integers using comprehension.

# Input:
# t = (("11", "22"), ("33", "44"))

# Output:
# ((11, 22), (33, 44))

t = (("11", "22"), ("33", "44"))

result = tuple(tuple(int(num) for num in group) for group in t)

print(result)

