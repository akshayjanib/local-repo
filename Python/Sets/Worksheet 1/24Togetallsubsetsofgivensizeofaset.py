# 24. Python program to get all subsets
# of given size of a set

# Story:
# How many different teams of 3
# can you make from 5 kids?

# Sample Input:
# kids = {"Amy", "Bob", "Cara", "Dan", "Eva"}
# size = 3

# Sample Output:
# ('Amy', 'Bob', 'Cara')

# Tip:
# Use itertools.combinations()

from itertools import combinations

kids = {"Amy", "Bob", "Cara", "Dan", "Eva"}

size = 3

teams = combinations(kids, size)

for team in teams:
    print(team)

