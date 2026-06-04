# 4. Python - Remove items from Set

# Story:
# You want to take out an old toy from your toy box.

# Sample Input:
# toys = {"robot", "car", "doll"}
# remove "doll"

# Sample Output:
# {"robot", "car"}

# Tip:
# remove() gives an error if the item is not found.
# discard() does not give an error.

toys = {"robot", "car", "doll"}

toys.remove("doll")

print(toys)

