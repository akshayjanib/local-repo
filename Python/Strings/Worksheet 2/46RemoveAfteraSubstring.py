# 46. Remove After a Substring

# Input:
# String = "abcdeFGhiJK"
# Substring = "FG"

# Expected Output:
# "abcdeFG"

string = "abcdeFGhiJK"
sub = "FG"

index = string.find(sub)

if index != -1:
    result = string[:index + len(sub)]
else:
    result = string

print(result)