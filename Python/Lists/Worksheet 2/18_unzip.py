"""Task: Write a Python program to unzip a list of tuples into individual lists.
Sample input: [(1, 'a'), (2, 'b'), (3, 'c')]
Output: [1, 2, 3], ['a', 'b', 'c']"""
lst = [(1, 'a'), (2, 'b'), (3, 'c')]

list1 = []
list2 = []

for i, j in lst:
    list1.append(i)
    list2.append(j)

print("Output:", list1, list2)