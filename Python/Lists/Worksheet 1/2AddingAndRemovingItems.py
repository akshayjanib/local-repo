"""2. Adding and Removing Items
Append "orange" to the 
fruits list.
Insert "mango" at the second position.
Remove "apple" from the list.
Use the 
pop() method to remove the last item.
Clear the entire list."""

# Create list
fruits = ["apple", "banana", "cherry"]

# Append "orange"
fruits.append("orange")
print("After append:", fruits)

# Insert "mango" at second position
fruits.insert(1, "mango")
print("After insert:", fruits)

# Remove "apple"
fruits.remove("apple")
print("After remove:", fruits)

# Remove last item using pop()
fruits.pop()
print("After pop:", fruits)

# Clear the entire list
fruits.clear()
print("After clear:", fruits)