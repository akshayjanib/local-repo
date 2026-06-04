""" Sorting and Copying Lists
Log Session a list of numbers: [3, 1, 4, 2, 5].
Sort the list in ascending order.
Sort the list in descending order.
Copy the sorted list to a new list.
Print both lists to verify they are separate copies."""
# Create list
nums = [3, 1, 4, 2, 5]

# Sort in ascending order
nums.sort()
print("Ascending order:", nums)

# Sort in descending order
nums.sort(reverse=True)
print("Descending order:", nums)

# Copy list to a new list
new_list = nums.copy()

# Print both lists
print("Original list:", nums)
print("Copied list:", new_list)