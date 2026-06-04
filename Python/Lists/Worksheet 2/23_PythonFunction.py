"""Task: Write a Python function that generates all the permutations of the elements in a given list.
Sample input: [1, 2, 3]
Output: [[1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1]]"""


from itertools import permutations

lst = [1, 2, 3]

result = list(permutations(lst))

# Convert tuples to lists
result = [list(p) for p in result]

print("Output:", result)