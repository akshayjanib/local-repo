# 44. Split String into Groups of n Characters

# Input:
# "abcdefgh"
# n = 3

# Expected Output:
# ['abc', 'def', 'gh']

string = "abcdefgh"
n = 3

result = [string[i:i+n] for i in range(0, len(string), n)]

print(result)