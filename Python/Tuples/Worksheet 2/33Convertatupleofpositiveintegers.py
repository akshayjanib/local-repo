# 33. Description: Convert a tuple of positive integers
# into a single integer by concatenating their values.

# Input:
# t = (1, 2, 3)

# Output:
# 123

t = (1, 2, 3)

result = int(''.join(str(num) for num in t))

print(result)

