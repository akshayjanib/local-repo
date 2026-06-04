# 39. Validate a Password String

# Input:
# "MyPass123@"

# Expected Output:
# Valid password: Yes

password = "MyPass123@"

valid = (
    len(password) >= 8 and
    any(c.isupper() for c in password) and
    any(c.islower() for c in password) and
    any(c.isdigit() for c in password) and
    any(not c.isalnum() for c in password)
)

if valid:
    print("Valid password: Yes")
else:
    print("Valid password: No")