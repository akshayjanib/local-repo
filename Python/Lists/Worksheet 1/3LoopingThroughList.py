"""3. Looping Through Lists
Log Session a list of numbers from 1 to 5.
Use a 
for loop to print each number.
Use a 
while loop to print each number.
Use list comprehension to create a new list with each number squared"""
# Create list of numbers from 1 to 5
nums = [1, 2, 3, 4, 5]

# Using for loop
print("Using for loop:")
for n in nums:
    print(n)

# Using while loop
print("Using while loop:")
i = 0
while i < len(nums):
    print(nums[i])
    i += 1

# Using list comprehension to create squared list
squares = [n*n for n in nums]

print("Squared list:", squares)