"""7. List Methods Practice
Log Session a list: colors = ["red", "green", "blue", "green"].
Use the count() method to find how many times "green" appears.
Use the index() method to find the position of "blue".
Reverse the list using the reverse() method.
Clear the list using the clear() method."""

# Create list
colors = ["red", "green", "blue", "green"]

# Count how many times "green" appears
print("Count of green:", colors.count("green"))

# Find position of "blue"
print("Index of blue:", colors.index("blue"))

# Reverse the list
colors.reverse()
print("Reversed list:", colors)

# Clear the list
colors.clear()
print("After clear:", colors)