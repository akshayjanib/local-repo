# 19. Python program to convert Set to String

# Story:
# You turn your collection of letters
# into a cool code word.

# Sample Input:
# letters = {"A", "B", "C"}

# Sample Output:
# "BAC"

# Tip:
# Set has no fixed order.
# Use sorted() if you want alphabetical order.

letters = {"A", "B", "C"}

result = ''.join(letters)

print(result)
