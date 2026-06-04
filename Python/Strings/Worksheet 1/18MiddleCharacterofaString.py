# 18. Print the Middle Character(s) of a String

# Input:
# "python"

# Expected Output:
# Middle characters: 't' and 'h'

string = "python"

n = len(string)

if n % 2 == 0:
    print("Middle characters:", string[n//2 - 1], "and", string[n//2])
else:
    print("Middle character:", string[n//2])