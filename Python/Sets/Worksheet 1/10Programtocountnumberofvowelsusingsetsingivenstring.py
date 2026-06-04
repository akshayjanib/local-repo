# 10. Python program to count number of vowels
# using sets in a given string

# Story:
# You want to count the vowels
# in your secret code message.

# Sample Input:
# msg = "hello world"

# Sample Output:
# 3

# Tip:
# Vowels can be put in a set for quick checking.

msg = "hello world"

vowels = {'a', 'e', 'i', 'o', 'u'}

count = 0

for ch in msg:

    if ch in vowels:
        count += 1

print(count)

