# 21. Python - Convert a set into dictionary

# Story:
# Give each pet a number for your pet show.

# Sample Input:
# pets = {"dog", "cat", "fish"}

# Sample Output:
# {'dog': 0, 'cat': 1, 'fish': 2}

# Tip:
# Use enumerate() to assign numbers.

pets = {"dog", "cat", "fish"}

result = {}

for index, pet in enumerate(pets):

    result[pet] = index

print(result)

