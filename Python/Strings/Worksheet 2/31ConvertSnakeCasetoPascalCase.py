# 31. Convert Snake Case to Pascal Case

# Input:
# "my_variable_name"

# Expected Output:
# "MyVariableName"

snake = "my_variable_name"

pascal = ''.join(word.capitalize() for word in snake.split('_'))

print(pascal)