# 28. Description: Given a list of pairs (tuples),
# separate each position into its own list (unzipping).

# Input:
# lst = [(1, 'a'), (2, 'b'), (3, 'c')]

# Output:
# [1, 2, 3]
# ['a', 'b', 'c']

lst = [(1, 'a'), (2, 'b'), (3, 'c')]

numbers, letters = zip(*lst)

print(list(numbers))
print(list(letters))

