# 1. Check if a String is a Palindrome or Symmetrical

# Input:
# "madam"

# Expected Output:
# Palindrome: Yes
# Symmetrical: Yes

string = "madam"

# Palindrome Check
if string == string[::-1]:
    print("Palindrome: Yes")
else:
    print("Palindrome: No")

# Symmetrical Check
mid = len(string) // 2

if len(string) % 2 == 0:
    first = string[:mid]
    second = string[mid:]
else:
    first = string[:mid]
    second = string[mid + 1:]

if first == second:
    print("Symmetrical: Yes")
else:
    print("Symmetrical: No")