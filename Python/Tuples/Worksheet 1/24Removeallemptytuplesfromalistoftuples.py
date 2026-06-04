# 24. Description: Remove all empty tuples
# from a list of tuples and print the cleaned list.

# Input:
# lst = [(), (), ('a', 'b'), ('c',)]

# Output:
# [('a', 'b'), ('c',)]

lst = [(), (), ('a', 'b'), ('c',)]

result = [t for t in lst if t]

print(result)

