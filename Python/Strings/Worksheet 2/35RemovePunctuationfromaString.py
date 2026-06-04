# 35. Remove Punctuation from a String

# Input:
# "Hello, world! How are you?"

# Expected Output:
# "Hello world How are you"

import string

text = "Hello, world! How are you?"

result = ""

for ch in text:
    if ch not in string.punctuation:
        result += ch

print(result)