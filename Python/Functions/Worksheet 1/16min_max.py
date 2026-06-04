# 16. Question: Write a function min_max(numbers)
# that returns both the smallest and largest number in a list.

# Sample data:
# small, large = min_max([8, 3, 5, 2, 10])
# print("Smallest:", small)
# print("Largest:", large)

# Expected output:
# Smallest: 2
# Largest: 10

def min_max(numbers):

    smallest = min(numbers)
    largest = max(numbers)

    return smallest, largest

small, large = min_max([8, 3, 5, 2, 10])

print("Smallest:", small)
print("Largest:", large)