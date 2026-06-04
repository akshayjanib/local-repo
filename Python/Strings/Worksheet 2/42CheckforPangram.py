# 42. Check for Pangram

# Input:
# "The quick brown fox jumps over the lazy dog"

# Expected Output:
# Is pangram: Yes

sentence = "The quick brown fox jumps over the lazy dog"

alphabet = set("abcdefghijklmnopqrstuvwxyz")

if alphabet <= set(sentence.lower()):
    print("Is pangram: Yes")
else:
    print("Is pangram: No")