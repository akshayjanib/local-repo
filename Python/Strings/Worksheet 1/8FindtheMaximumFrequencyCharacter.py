# 8. Find the Maximum Frequency Character

# Input:
# "banana"

# Expected Output:
# Maximum frequency character: 'a'

string = "banana"

max_char = max(set(string), key=string.count)

print("Maximum frequency character:", max_char)