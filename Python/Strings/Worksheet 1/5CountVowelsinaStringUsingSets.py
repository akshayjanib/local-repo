# 5. Count Vowels in a String Using Sets

# Input:
# "education"

# Expected Output:
# Vowels Count: 5

string = "education"

vowels = {'a', 'e', 'i', 'o', 'u'}

count = 0

for ch in string:

    if ch in vowels:
        count += 1

print("Vowels Count:", count)