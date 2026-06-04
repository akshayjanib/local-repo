# 16. Python program to check whether a given string
# is Heterogram or not

# Story:
# Does your word have only different letters,
# with no repeats?

# Sample Input:
# word = "lamp"

# Sample Output:
# Yes

# Sample Input:
# word = "hello"

# Sample Output:
# No

# Tip:
# Compare len(set(word)) and len(word)

word = "lamp"

if len(set(word)) == len(word):
    print("Yes")
else:
    print("No")


word = "hello"

if len(set(word)) == len(word):
    print("Yes")
else:
    print("No")

