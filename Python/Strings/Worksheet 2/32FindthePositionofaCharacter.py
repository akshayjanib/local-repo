# 32. Find the Position of a Character in the k-th Word

# Input:
# List = ["hello", "world"]
# k = 2
# char = "r"

# Expected Output:
# Position: 2

words = ["hello", "world"]
k = 2
char = "r"

position = words[k - 1].find(char)

print("Position:", position)