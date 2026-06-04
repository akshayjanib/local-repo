# 12. Python - Program to accept the strings
# which contain all vowels

# Story:
# Find all words that have
# a, e, i, o, and u.

# Sample Input:
# words = ["education", "python", "sequoia"]

# Sample Output:
# ["education", "sequoia"]

# Tip:
# Check if all vowels are present in the word.

words = ["education", "python", "sequoia"]

vowels = set("aeiou")

result = []

for word in words:

    if vowels.issubset(set(word)):
        result.append(word)

print(result)
