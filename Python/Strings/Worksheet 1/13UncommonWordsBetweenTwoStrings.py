# 13. Find Uncommon Words Between Two Strings

# Input:
# str1 = "red blue green"
# str2 = "blue yellow red"

# Expected Output:
# Uncommon words: ['green', 'yellow']

str1 = "red blue green"
str2 = "blue yellow red"

set1 = set(str1.split())
set2 = set(str2.split())

result = list(set1 ^ set2)

print("Uncommon words:", result)