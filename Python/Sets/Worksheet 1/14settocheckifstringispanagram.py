# 14. Python set to check if string is pangram

# Story:
# Does your sentence use every letter in the alphabet?

# Sample Input:
# sentence = "The quick brown fox jumps over a lazy dog"

# Sample Output:
# Yes

# Tip:
# Compare the set of letters with alphabet letters.

sentence = "The quick brown fox jumps over a lazy dog"

alphabet = set("abcdefghijklmnopqrstuvwxyz")

letters = set(sentence.lower())

if alphabet <= letters:
    print("Yes")
else:
    print("No")

