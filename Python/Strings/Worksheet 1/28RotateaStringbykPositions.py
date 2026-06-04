# 28. Rotate a String by k Positions

# Input:
# String = "hello"
# k = 2

# Expected Output:
# "lohel"

string = "hello"
k = 2

result = string[-k:] + string[:-k]

print(result)