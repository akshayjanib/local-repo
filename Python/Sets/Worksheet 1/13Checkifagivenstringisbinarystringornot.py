# 13. Python - Check if a given string is binary string or not

# Story:
# Is your note just 0s and 1s?

# Sample Input:
# note = "101010"

# Sample Output:
# Yes

# Sample Input:
# note = "1201"

# Sample Output:
# No

# Tip:
# set(note) shows unique characters in the string.

note = "101010"

if set(note) <= {'0', '1'}:
    print("Yes")
else:
    print("No")


note = "1201"

if set(note) <= {'0', '1'}:
    print("Yes")
else:
    print("No")
