# 4. Remove the i-th Character from a String

# Input:
# string = "Python"
# i = 2

# Expected Output:
# "Pythn"

string = "Python"

i = 2

result = string[:i] + string[i + 1:]

print(result)