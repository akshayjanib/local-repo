# 6. Eliminate Duplicate Characters from a String

# Input:
# "programming"

# Expected Output:
# "progamin"

string = "programming"

result = ""

for ch in string:

    if ch not in result:
        result += ch

print(result)