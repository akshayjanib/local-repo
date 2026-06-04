# 5. Python - Check if two lists have at least one element common

# Story:
# You and your friend want to see
# if you both like any of the same cartoons.

# Sample Input:
# my_favs = ["Tom", "Jerry", "Ben 10"]
# friend_favs = ["Powerpuff", "Jerry", "Scooby"]

# Sample Output:
# Yes! "Jerry" is common.

# Tip:
# Use set intersection to find common elements.

my_favs = ["Tom", "Jerry", "Ben 10"]
friend_favs = ["Powerpuff", "Jerry", "Scooby"]

common = set(my_favs).intersection(set(friend_favs))

if common:
    print("Yes!", list(common)[0], "is common.")
else:
    print("No common elements.")

