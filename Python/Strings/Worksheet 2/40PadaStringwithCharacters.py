# 40. Pad a String with Characters

# Input:
# "cat"
# Length = 6
# Pad char = "*"

# Expected Output:
# "***cat"

text = "cat"
length = 6
pad_char = "*"

result = text.rjust(length, pad_char)

print(result)