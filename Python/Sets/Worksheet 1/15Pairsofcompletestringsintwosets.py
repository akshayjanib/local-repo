# 15. Python Set - Pairs of complete strings in two sets

# Story:
# Pick a word from each basket to make a pair
# that covers all 26 letters.

# Sample Input:
# A = {"abcdefghijklmnopqrstuvwxyz", "abc"}
# B = {"mnop", "qrst"}

# Tip:
# Combine pairs and check if all alphabet letters are covered.

A = {"abcdefghijklmnopqrstuvwxyz", "abc"}
B = {"mnop", "qrst"}

alphabet = set("abcdefghijklmnopqrstuvwxyz")

found = False

for a in A:

    for b in B:

        combined = set(a + b)

        if alphabet <= combined:

            print("Complete Pair:", a, "+", b)

            found = True

if not found:

    print("No complete pair found")