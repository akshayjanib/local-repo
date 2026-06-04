# 11. Concatenated string with uncommon characters in Python

# Story:
# You and your friend invent two words.
# Make a mashup with only letters not shared by both.

# Sample Input:
# word1 = "apple"
# word2 = "orange"

# Sample Output:
# "plrng"

# Tip:
# set(word1) ^ set(word2)
# gives uncommon characters.

word1 = "apple"
word2 = "orange"

common = set(word1) & set(word2)

result = ""

for ch in word1 + word2:

    if ch not in common:
        result += ch

print(result)

