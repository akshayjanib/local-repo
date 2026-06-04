# 23. Python - Intersection of two lists

# Story:
# Which stickers do you and your friend both have?

# Sample Input:
# mine = ["dino", "star", "moon"]
# yours = ["star", "rocket", "moon"]

# Sample Output:
# {"star", "moon"}

# Tip:
# Sets automatically remove duplicates.

mine = ["dino", "star", "moon"]
yours = ["star", "rocket", "moon"]

common = set(mine).intersection(set(yours))

print(common)

