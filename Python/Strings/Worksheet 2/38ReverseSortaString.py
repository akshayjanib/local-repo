# 38. Reverse Sort a String

# Input:
# "python"

# Expected Output:
# "ytponh"

string = "python"

result = ''.join(sorted(string, reverse=True))

print(result)