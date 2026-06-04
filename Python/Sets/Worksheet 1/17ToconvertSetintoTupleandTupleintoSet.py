# 17. Python program to convert Set into Tuple
# and Tuple into Set

# Story:
# You line up your toys (tuple — order matters),
# then put them in a toy box (set — order doesn’t matter).

# Sample Input:
# toys_set = {"teddy", "robot", "ball"}

# Sample Output:
# ("teddy", "robot", "ball")

# Tip:
# Order may change when converting from set.

toys_set = {"teddy", "robot", "ball"}

toys_tuple = tuple(toys_set)

print(toys_tuple)

# Convert tuple back to set

new_set = set(toys_tuple)

print(new_set)

