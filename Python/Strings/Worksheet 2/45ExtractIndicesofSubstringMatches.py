# 45. Extract Indices of Substring Matches

# Input:
# String = "abracadabra"
# Substring = "abra"

# Expected Output:
# [0, 7]

string = "abracadabra"
sub = "abra"

result = []

for i in range(len(string)):
    if string[i:i+len(sub)] == sub:
        result.append(i)

print(result)