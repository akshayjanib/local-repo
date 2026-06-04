# 23. Description: Change the last value in every tuple
# in a list to a given value.

# Input:
# lst = [(10, 20, 40), (40, 50, 60), (70, 80, 90)]
# New value: 100

# Output:
# [(10, 20, 100), (40, 50, 100), (70, 80, 100)]

lst = [(10, 20, 40), (40, 50, 60), (70, 80, 90)]

result = [t[:-1] + (100,) for t in lst]

print(result)

