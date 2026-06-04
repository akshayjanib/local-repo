# 9. Check if a String Contains Special Characters

# Input:
# "Hello@123"

# Expected Output:
# Contains special character: Yes

string = "Hello@123"

special = False

for ch in string:

    if not ch.isalnum():
        special = True
        break

if special:
    print("Contains special character: Yes")
else:
    print("Contains special character: No")