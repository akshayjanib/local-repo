# 14. Swap Commas and Dots in a String

# Input:
# "23,45.89,78.90"

# Expected Output:
# "23.45,89.78,90"

string = "23,45.89,78.90"

temp = string.replace(',', '#')

temp = temp.replace('.', ',')

result = temp.replace('#', '.')

print(result)