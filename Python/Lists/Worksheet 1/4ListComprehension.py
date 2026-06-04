""" List Comprehension
Log Session a list of fruits: "apple", "banana", "cherry", "kiwi", "mango".
Use list comprehension to create a new list containing fruits with the letter "a".
Convert all fruit names to uppercase using list comprehension.
Replace "banana" with "orange" using list comprehension."""

# Create list of fruits
fruits = ["apple", "banana", "cherry", "kiwi", "mango"]

# Fruits containing letter 'a'
a_fruits = [f for f in fruits if 'a' in f]
print("Fruits with 'a':", a_fruits)

# Convert all fruit names to uppercase
upper_fruits = [f.upper() for f in fruits]
print("Uppercase fruits:", upper_fruits)

# Replace 'banana' with 'orange'
new_list = ["orange" if f == "banana" else f for f in fruits]
print("After replacement:", new_list)
