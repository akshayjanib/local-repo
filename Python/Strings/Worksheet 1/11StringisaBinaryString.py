# 11. Check If a String is a Binary String

# Input:
# "101101"

# Expected Output:
# Is binary string: Yes

string = "101101"

if set(string) <= {'0', '1'}:
    print("Is binary string: Yes")
else:
    print("Is binary string: No")