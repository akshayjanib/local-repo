# 22. Python program to find union of n arrays

# Story:
# Collect favorite colors from all your classmates.

# Sample Input:
# friends_colors = [
#     ["red", "blue"],
#     ["green", "red"],
#     ["yellow", "blue"]
# ]

# Sample Output:
# {'red', 'blue', 'green', 'yellow'}

# Tip:
# Union removes duplicate values.

friends_colors = [
    ["red", "blue"],
    ["green", "red"],
    ["yellow", "blue"]
]

result = set()

for colors in friends_colors:

    result.update(colors)

print(result)
