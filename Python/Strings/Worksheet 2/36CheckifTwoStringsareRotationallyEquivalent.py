# 36. Check if Two Strings are Rotationally Equivalent

# Input:
# "abcde"
# "cdeab"

# Expected Output:
# Rotationally equivalent: Yes

s1 = "abcde"
s2 = "cdeab"

if len(s1) == len(s2) and s2 in (s1 + s1):
    print("Rotationally equivalent: Yes")
else:
    print("Rotationally equivalent: No")