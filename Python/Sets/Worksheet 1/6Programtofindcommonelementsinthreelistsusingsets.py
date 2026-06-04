# 6. Python program to find common elements
# in three lists using sets

# Story:
# Three friends want to pick a movie everyone likes.

# Sample Input:
# a = ["Toy Story", "Frozen", "Moana"]
# b = ["Moana", "Coco", "Frozen"]
# c = ["Frozen", "Moana", "Up"]

# Sample Output:
# ["Frozen", "Moana"]

# Tip:
# Use set.intersection()

a = ["Toy Story", "Frozen", "Moana"]
b = ["Moana", "Coco", "Frozen"]
c = ["Frozen", "Moana", "Up"]

common_movies = set(a).intersection(b, c)

print(list(common_movies))
