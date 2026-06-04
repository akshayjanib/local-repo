# 22. Description: Sort a list of tuples by the total
# number of digits across all elements in each tuple.

# Input:
# lst = [(1, 2), (10, 11), (3, 44)]

# Output:
# [(1, 2), (3, 44), (10, 11)]

lst = [(1, 2), (10, 11), (3, 44)]

result = sorted(lst, key=lambda x: len(str(x[0])) + len(str(x[1])))

print(result)
